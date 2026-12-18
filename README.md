# RED PIANO

A premium macOS piano instrument plugin built with C++ and JUCE.

## Targets
- macOS AU
- macOS VST3
- Standalone application
- Apple Silicon first; Intel compatibility depends on the final dependency/build matrix.

## Current status — foundation
This repository currently contains the JUCE project scaffold and the first custom interface.
The sampler engine is not implemented yet, so this build is not yet a playable piano.

## Build requirements
- macOS 11 or later
- Xcode with Command Line Tools
- CMake 3.22+
- Internet access for the first configure, because CMake downloads JUCE 8.0.6 using FetchContent.

## Build
From the repository root:

```bash
cmake -B build -G Xcode
cmake --build build --config Release
```

Open `build/RED_PIANO.xcodeproj` in Xcode to inspect and build individual targets.

## Planned audio work
1. Polyphonic sample playback engine and MIDI voice management.
2. Sample import and mapping.
3. NPNO format support only after its file specification or a legally usable decoder is available.
4. Piano processing, effects, preset persistence, and library management.

## NPNO compatibility note
The `.npno` extension alone does not define a public file specification. Genuine support requires a documented format, an authorized SDK, or a legally usable decoder. The project will not claim NPNO loading until real files can be parsed and tested.

## Plugin formats
AU and VST3 are configured. VST2 is intentionally excluded because Steinberg discontinued licensing for new VST2 development.
