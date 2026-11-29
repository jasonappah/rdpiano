# Legacy compatibility patch

Builds this fork under the plugin ID used by RdPiano releases from **before 21 May 2025**, at about the same loudness, so that projects made with those releases open with the fixed plugin.

## Why it exists

Two upstream changes get in the way of updating an old project:

- **The plugin ID changed.** [giulioz/rdpiano#20](https://github.com/giulioz/rdpiano/pull/20) changed the manufacturer code from `RDPN` to `GlZs` (and the company name from "RdPiano" to "Giulio Zausa"). VST3 and AU identify plugins by that code, so hosts treat newer builds as a different plugin and old projects don't find them ([giulioz/rdpiano#25](https://github.com/giulioz/rdpiano/issues/25)).
- **It got louder.** The MKS-20 ROMs, 32-bit output, chorus and mid EQ added in June and July 2025 raised the level by roughly 7 to 20 dB, depending on patch and chorus. Changing the default volume wouldn't help, because projects restore their own saved volume.

## When to use it

| Your situation | Build |
|---|---|
| Projects saved with a release from before 21 May 2025 | With this patch |
| Projects saved with a newer release | Without it |
| Starting fresh | Without it |

Projects saved with the patched build keep using the old ID, so they need a patched (or old) build from then on.

## What it changes

- Restores the old manufacturer code and company name.
- Adds a fixed output trim per patch, with separate values for chorus on and off.

It does **not** restore the old sound. Old projects get the current ROMs, chorus and EQ, so the tone will differ.

## Building

Prebuilt versions are on the [downloads list](../../README.md#plugin-downloads) under "Legacy ID". To build it yourself:

From the repository root, on a commit that contains the resampling fix ([#1](https://github.com/jasonappah/rdpiano/pull/1)):

```sh
git apply patches/legacy-compat/legacy-compat.patch
```

Then build as described in the [main README](../../README.md#building). Undo with `git apply -R patches/legacy-compat/legacy-compat.patch`.

**Before building on macOS:** the generated Xcode project installs the result into `~/Library/Audio/Plug-Ins`, *deleting* any plugin with the same filename there. Back up the old plugin first.

To replace an old release, quit the DAW, move the old `rdpiano_juce.vst3` out of the plug-ins folder, and put the new one in its place. Don't keep both installed: they have the same ID.

## What was tested

VST3 on macOS arm64, in a headless host, against a January 2025 release:

- VST3 class IDs and all existing parameter IDs are identical.
- State saved by the old plugin loads correctly for all 16 patches.
- Loudness (K-weighted, single notes at three velocities, chorus on and off) averages the same per patch and is within 1 dB in every case. Chords can still differ: a 4-note Piano 1 chord measured about 2.7 dB louder (RMS).

The VST3 class IDs also match on the Windows and Linux builds, which pass pluginval. Not tested: opening a real project in a DAW, AU, LV2, or anything by hand on Windows and Linux.

## Maintaining it

If the patch stops applying, the pieces to carry over are the two `.jucer` attributes and the trim in `processBlock`. If the sound or level of the plugin changes, the trim values have to be measured again.
