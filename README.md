# Cold — Audio Unit (AU) Reverb Plugin

**Cold** is a stereo Audio Unit (`AU`) reverb plugin built with **JUCE 7** and **CMake**, featuring a custom graphical editor designed to display reliably in macOS DAWs (Logic Pro, GarageBand, Ableton Live, FL Studio, etc.).

## What was fixed for visual display in DAWs
- `hasEditor()` explicitly returns `true` and instantiates `ColdAudioProcessorEditor`.
- `ColdAudioProcessorEditor` sets an explicit non-zero size (`setSize(480, 260)`) in its constructor.
- Valid 4-character Audio Unit identifiers:
  - Manufacturer Code: `Cold` (uppercase first letter for `auval`)
  - Plugin Code: `Cld1`
  - AU Type: `aufx` (`kAudioUnitType_Effect`)

## Build Locally on macOS
1. Install Xcode and CMake (`brew install cmake`).
2. From inside the `Cold-AU-Project` folder, run:
   ```bash
   cmake -B build -G Xcode -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release --target Cold_AU
   ```
3. The built plugin is automatically copied to:
   `~/Library/Audio/Plug-Ins/Components/Cold.component`

## Build with GitHub Actions
Push this folder to a GitHub repository with a `main` branch. The workflow in `.github/workflows/build-au.yml` will build `Cold.component` on macOS and upload `Cold-macOS-AU.zip` as a workflow artifact.

## Verify in Terminal (macOS)
```bash
auval -v aufx Cld1 Cold
```
