# Cold — Audio Unit (AU) Reverb Plugin

**Cold** is a stereo Audio Unit (`AU`) reverb plugin built with **JUCE 9.0.7** and **CMake**, updated for **Xcode 27 / macOS 27.2 SDK** compatibility.

## What was updated in v2
- Upgraded `FetchContent` JUCE tag from `7.0.12` to `9.0.7` to resolve the `CGWindowListCreateImage` obsoleted API error on macOS 15+ / Xcode 27.2.
- Updated `juce::Font(...)` calls in `PluginEditor.cpp` to `juce::FontOptions(...)` for JUCE 9.

## Build Locally on macOS
1. Install Xcode and CMake (`brew install cmake`).
2. From inside the `Cold-AU-Project` folder, run:
   ```bash
   cmake -B build -G Xcode -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release --target Cold_AU
   ```
3. The built plugin is automatically copied to:
   `~/Library/Audio/Plug-Ins/Components/Cold.component`

## Verify in Terminal (macOS)
```bash
auval -v aufx Cld1 Cold
```
