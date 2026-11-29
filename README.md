# About this fork

This is a fork of [giulioz/rdpiano](https://github.com/giulioz/rdpiano), all credit for RdPiano goes to Giulio Zausa and its contributors. It exists to keep the plugin usable while upstream, which [no longer takes updates](https://github.com/giulioz/rdpiano/pull/41), moves to Gearmulator.

What's different here:

- **Noise and crackling fixed** ([#1](https://github.com/jasonappah/rdpiano/pull/1)): very loud bursts when loading a project, constant clicks at 88.2 kHz and above, clicks when the host varies its buffer size, and host buffer contents played as audio. Related upstream reports: [#11](https://github.com/giulioz/rdpiano/issues/11), [#31](https://github.com/giulioz/rdpiano/issues/31) and probably [#6](https://github.com/giulioz/rdpiano/issues/6). The loading burst comes from older builds, such as January 2025; later upstream code already avoided it.
- **Crash fixed**: uninitialised sound chip state could crash the plugin when it was created.
- **Old projects**: the plugin ID changed upstream in May 2025, so projects from before that don't find newer builds. A [compatibility patch](patches/legacy-compat/README.md) builds this fork with the old ID and matching loudness.

The fixes were tested in depth on macOS (arm64, VST3) in a headless host. Every VST3 build on macOS, Windows and Linux is also checked with pluginval (44.1 to 192 kHz, without the GUI). They haven't been tested by hand on Windows or Linux.

# Upstream's note

This project is staying here for archival purposes, since it documents how the original chips work with silicon traces and verilog code.

The actual audio plugin, though, is gonna be moved soon to the [Gearmulator project](https://github.com/dsp56300/gearmulator).

# RdPiano [![RdPiano](https://github.com/giulioz/rdpiano/actions/workflows/main.yml/badge.svg)](https://github.com/giulioz/rdpiano/actions/workflows/main.yml)

RdPiano accurately emulates SA-synthesis digital pianos, such as the Roland MKS-20, RD1000 and the Rhodes MK-80 electric piano.
It simulates the CPU-B board reused in different models, emulating the CPU and the custom chips. The emulation of the custom chips is derived from silicon analysis.
It also approximates the BBD chorus and tremolo effect, albeit less accurately than the digital emulation.

![UI](docs/ui_screenshot.png)

**Demo video:** [https://www.youtube.com/watch?v=7w0uvZ-OZ7U](https://www.youtube.com/watch?v=7w0uvZ-OZ7U)

[![Youtube demo](https://img.youtube.com/vi/7w0uvZ-OZ7U/hqdefault.jpg)](https://www.youtube.com/watch?v=7w0uvZ-OZ7U)

## Plugin downloads

| | Standard | Legacy ID |
|---|---|---|
| macOS (12+) | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-macos-VST3.zip) · [AU](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-macos-AU.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-macos-Standalone.zip) | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-macos-VST3.zip) · [AU](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-macos-AU.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-macos-Standalone.zip) |
| Windows | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-windows-VST3.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-windows-Standalone.zip) | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-windows-VST3.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-windows-Standalone.zip) |
| Linux | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-linux-VST3.zip) · [LV2](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-linux-LV2.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-standard-linux-Standalone.zip) | [VST3](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-linux-VST3.zip) · [LV2](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-linux-LV2.zip) · [Standalone](https://github.com/jasonappah/rdpiano/releases/download/latest/RdPiano-legacy-linux-Standalone.zip) |

Use **Standard**, unless you have projects saved with a release from before 21 May 2025: those only find the **Legacy ID** builds ([why](patches/legacy-compat/README.md)). Both contain a file with the same name, so install one or the other.

**NOTE (Windows)**: If you are having troubles with Windows 10, it's possible you need to install the [Visual C++ 2022 Redistributable](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist?view=msvc-170#latest-microsoft-visual-c-redistributable-version).

**NOTE (MacOS)**: If you are having troubles with MacOS, it's possible your operating system is blocking the plugin because it's coming from an unregister developer. You can allow this plugin by running this command on a terminal:

```sudo xattr -rd com.apple.quarantine /Users/<yourusername>/Library/Audio/Plug-Ins/Components/RRV10.component```

More info on this guide: https://www.osirisguitar.com/2020/04/01/how-to-make-unsigned-vsts-work-in-macos-catalina/

## Content

- **rdpiano_juce**: a plugin (VSTi/AU) version of the emulator, to be used with DAWs
- **librdpiano**: a dependency-free version of the emulator, to be used as a library in other software, also builds a test standalone app with SDL
- **re_stuff**: tooling used during the reverse engineering process, mostly for educational purposes

## Building

- Clone the repository
- Download [Projucer](https://juce.com/download/)
- Open with Projucer rdpiano_juce/rdpiano_juce.jucer
- Generate the version you need (Visual Studio for Windows, iOS, MacOS, Linux Makefile)
- use your IDE of choice (Visual Studio/XCode) or `make` to build

## Acknowledgements

- 6800 CPU emulation code taken from [MAME](https://github.com/mamedev/mame)
- [InfoSecDJ](https://siliconpr0n.org/archive/doku.php?id=infosecdj:start), [Furrtek](http://furrtek.free.fr/), Jotego, Skutis and others for the help with silicon RE
- [Sean Costello](https://valhalladsp.com/) for the [info](https://gearspace.com/board/showpost.php?p=9200326&postcount=18) on how to implement the chorus effect
- Dominic Mazzoni for the audio resample library
- [probonopd](https://github.com/probonopd) for the CI pipelines for building the JUCE plugin
