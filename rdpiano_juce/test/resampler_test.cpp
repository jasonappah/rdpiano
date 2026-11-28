// Standalone regression test for StreamingResampler (no JUCE needed):
//
//   cd rdpiano_juce/test
//   mkdir -p build
//   for f in resample resamplesubs filterkit; do
//     cc -O2 -c ../Source/resample/$f.c -o build/$f.o; done
//   c++ -std=c++17 -O2 resampler_test.cpp build/*.o -o build/resampler_test
//   ./build/resampler_test
//
// Streams a sine through the resampler and compares the output with an ideal
// sine, so any dropped, repeated, zero-filled or uninitialised sample shows up.

#include "../Source/resample/StreamingResampler.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

static const double pi = 3.14159265358979323846;
static const double freq = 440.0;
static int failures = 0;

static void check(double src, double dst, int block, bool vary) {
  StreamingResampler rs;
  if (!rs.prepare(dst, 20000, 32000)) {
    printf("FAIL prepare src=%g dst=%g\n", src, dst);
    failures++;
    return;
  }

  std::mt19937 rng(1);
  long rendered = 0, pos = 0;
  const long total = (long)(dst * 5);
  double worst = 0;
  std::vector<float> l(block), r(block);

  while (pos < total) {
    const int n = vary ? 1 + (int)(rng() % block) : block;
    // stale host memory: must be completely overwritten
    std::fill(l.begin(), l.end(), 1e30f);
    std::fill(r.begin(), r.end(), 1e30f);

    const bool ok = rs.process(
        src, l.data(), r.data(), n, [&](float *a, float *b, int frames) {
          for (int i = 0; i < frames; i++, rendered++) {
            a[i] = (float)std::sin(2 * pi * freq * rendered / src);
            b[i] = -a[i];
          }
        });
    if (!ok) {
      printf("FAIL process src=%g dst=%g block=%d\n", src, dst, block);
      failures++;
      return;
    }

    for (int i = 0; i < n; i++, pos++) {
      // the filter needs some history before it settles
      const double ideal =
          pos < dst * 0.02 ? 0 : std::sin(2 * pi * freq * pos / dst);
      const double error =
          pos < dst * 0.02
              ? std::max(0.0, std::abs((double)l[i]) - 1.2)
              : std::max(std::abs(l[i] - ideal), std::abs(r[i] + ideal));
      worst = std::max(worst, error);
    }
  }

  // No drift: source consumption has to track the output within the filter
  // reach (dozens of frames) plus one resampler chunk.
  const double lead = rendered - (double)pos * src / dst;
  const bool good = worst < 0.02 && lead >= 0 && lead < 256;
  if (!good) {
    printf("FAIL src=%5.0f dst=%6.0f block=%4d%s worst=%g lead=%g\n", src, dst,
           block, vary ? " (varying)" : "", worst, lead);
    failures++;
  }
}

// Switching between 20k and 32k patches must not restart or starve the stream
static void checkRateSwitch(double dst) {
  StreamingResampler rs;
  rs.prepare(dst, 20000, 32000);
  std::vector<float> l(512), r(512);
  for (int blockI = 0; blockI < 400; blockI++) {
    std::fill(l.begin(), l.end(), 1e30f);
    std::fill(r.begin(), r.end(), 1e30f);
    const bool ok =
        rs.process((blockI / 7) % 2 ? 32000 : 20000, l.data(), r.data(), 512,
                   [](float *a, float *b, int frames) {
                     std::fill(a, a + frames, 1.0f);
                     std::fill(b, b + frames, 1.0f);
                   });
    for (int i = 0; i < 512 && blockI > 0; i++)
      if (!ok || std::abs(l[i] - 1) > 0.02 || std::abs(r[i] - 1) > 0.02) {
        printf("FAIL rate switch dst=%g block=%d i=%d value=%g\n", dst, blockI,
               i, l[i]);
        failures++;
        return;
      }
  }
}

int main() {
  int cases = 0;
  for (double src : {20000.0, 32000.0})
    for (double dst : {8000.0, 11025.0, 16000.0, 22050.0, 32000.0, 44100.0,
                       48000.0, 88200.0, 96000.0, 176400.0, 192000.0})
      for (int block : {1, 3, 16, 32, 64, 128, 256, 441, 512, 1024, 2048, 8192})
        for (bool vary : {false, true}) {
          check(src, dst, block, vary);
          cases++;
        }
  for (double dst : {22050.0, 44100.0, 48000.0, 96000.0, 192000.0}) {
    checkRateSwitch(dst);
    cases++;
  }

  StreamingResampler unprepared;
  float x = 0;
  if (unprepared.process(20000, &x, &x, 1, [](float *, float *, int) {})) {
    printf("FAIL unprepared resampler claimed success\n");
    failures++;
  }

  printf("%d cases, %d failures\n", cases, failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
