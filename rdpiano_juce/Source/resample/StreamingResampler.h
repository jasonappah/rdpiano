#pragma once

#include "libresample.h"

#include <algorithm>
#include <cmath>

// Stereo, pull-based wrapper around libresample.
//
// libresample holds back some input (its filter reach) and may produce more
// output than requested, so the number of source frames needed for a host block
// can't be computed from the sample rate ratio alone. Instead of guessing, we
// keep asking the source for frames until the host block is completely filled.
// Surplus output stays inside libresample and starts the next block, so nothing
// is ever dropped or left unwritten, whatever the block size or sample rate.
class StreamingResampler {
public:
  StreamingResampler() = default;
  ~StreamingResampler() { close(); }

  StreamingResampler(const StreamingResampler &) = delete;
  StreamingResampler &operator=(const StreamingResampler &) = delete;

  // Allocates and clears all state. The source rate passed to process() can
  // then change freely between minSourceRate and maxSourceRate.
  bool prepare(double destRate, double minSourceRate, double maxSourceRate) {
    close();

    if (destRate <= 0.0)
      return false;

    destSampleRate = destRate;
    for (auto &handle : handles)
      handle = resample_open(1, destRate / maxSourceRate,
                             destRate / minSourceRate);

    if (!isPrepared()) {
      close();
      return false;
    }
    return true;
  }

  void close() {
    for (auto &handle : handles) {
      if (handle)
        resample_close(handle);
      handle = nullptr;
    }
  }

  bool isPrepared() const { return handles[0] && handles[1]; }

  // Writes exactly numFrames frames to outL/outR, calling
  // render(float *left, float *right, int frames) for source audio as needed.
  // Returns false, without touching the rest of the output, if libresample
  // can't make progress (e.g. source rate outside of the prepared range).
  template <typename Render>
  bool process(double sourceRate, float *outL, float *outR, int numFrames,
               Render &&render) {
    if (!isPrepared())
      return false;

    const double factor = destSampleRate / sourceRate;

    // Drain leftovers first: libresample accepts no input while it has any.
    int produced = feed(factor, 0, outL, outR, numFrames);
    if (produced < 0)
      return false;

    while (produced < numFrames) {
      const int remaining = numFrames - produced;
      const int frames =
          std::clamp((int)std::ceil(remaining / factor), 1, maxChunk);
      render(inL, inR, frames);

      const int n =
          feed(factor, frames, outL + produced, outR + produced, remaining);
      if (n < 0)
        return false;
      produced += n;
    }

    return true;
  }

private:
  // Much smaller than libresample's input buffer (>= 4096), so a chunk always
  // gets consumed whole.
  static constexpr int maxChunk = 512;

  int feed(double factor, int frames, float *outL, float *outR, int capacity) {
    int usedL = 0, usedR = 0;
    const int n = resample_process(handles[0], factor, inL, frames, 0, &usedL,
                                   outL, capacity);
    const int m = resample_process(handles[1], factor, inR, frames, 0, &usedR,
                                   outR, capacity);
    if (n < 0 || n != m || usedL != frames || usedR != frames)
      return -1;
    return n;
  }

  void *handles[2] = {nullptr, nullptr};
  double destSampleRate = 0.0;
  float inL[maxChunk] = {};
  float inR[maxChunk] = {};
};
