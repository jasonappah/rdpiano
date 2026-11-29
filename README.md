# About this fork

This is a fork of [giulioz/rdpiano](https://github.com/giulioz/rdpiano), all credit for RdPiano goes to Giulio Zausa and its contributors. It exists to keep the plugin usable while upstream, which [no longer takes updates](https://github.com/giulioz/rdpiano/pull/41), moves to Gearmulator.

What's different here:

- **Noise and crackling fixed** ([#1](https://github.com/jasonappah/rdpiano/pull/1)): very loud bursts when loading a project, constant clicks at 88.2 kHz and above, clicks when the host varies its buffer size, and host buffer contents played as audio. Related upstream reports: [#11](https://github.com/giulioz/rdpiano/issues/11), [#31](https://github.com/giulioz/rdpiano/issues/31) and probably [#6](https://github.com/giulioz/rdpiano/issues/6). The loading burst comes from older builds, such as January 2025; later upstream code already avoided it.
- **Crash fixed**: uninitialised sound chip state could crash the plugin when it was created.
- **Old projects**: the plugin ID changed upstream in May 2025, so projects from before that don't find newer builds. A [compatibility patch](patches/legacy-compat/README.md) builds this fork with the old ID and matching loudness.

The fixes were tested on macOS (arm64, VST3) in a headless host. They haven't been tested on Windows or Linux.

This fork has no downloads yet: [build it from source](#building). The links under "Plugin downloads" are upstream's builds, **without** these fixes.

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

These are upstream's builds and don't include this fork's fixes.

- [MacOS AU](https://github.com/giulioz/rdpiano/releases/download/latest/rdpiano_juce.component.macOS.zip)
- [MacOS VSTi](https://github.com/giulioz/rdpiano/releases/download/latest/rdpiano_juce.vst3.macOS.zip)
- [MacOS Standalone](https://github.com/giulioz/rdpiano/releases/download/latest/rdpiano_juce.app.macOS.zip)
- [Windows VSTi](https://github.com/giulioz/rdpiano/releases/download/latest/rdpiano_juce.vst3)
- [Windows Standalone](https://github.com/giulioz/rdpiano/releases/download/latest/rdpiano_juce.exe)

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
