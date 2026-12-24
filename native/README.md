# Rocket Native Demo

The portable C renderer reproduces the Java version’s ASCII rocket. It can be reused across:

- macOS (x64 and Apple Silicon)
- iOS / iPadOS through SwiftUI + C bridge
- Linux (x64 and ARM64)
- Windows (x64 and ARM64)
- optional bare-metal targets later

## Layout

- `c_core/` shared portable C renderer
- `desktop_demo/` console demo for Windows, Linux, and macOS
- `apple_demo/` SwiftUI wrapper files for an Xcode app target
- `CMakeLists.txt` CMake build for desktop
- `Makefile` simple Unix-like build

## Why this structure

This keeps the rendering logic in one place. The platform-specific layer is thin:

- desktop writes characters to `stdout`
- Apple app renders into a memory buffer and shows it in SwiftUI
- bare-metal can later write to UART or a framebuffer

## Build on Linux or macOS

### Make

```bash
make
./rocket_cli 5
```

### CMake

```bash
cmake -S . -B build
cmake --build build
./build/rocket_cli 5
```

## Build on Windows

### MSVC Developer Command Prompt

```bat
cl /O2 /W4 /TC c_core\rocket.c c_core\rocket_buffer.c desktop_demo\main.c /Fe:rocket_cli.exe
rocket_cli.exe 5
```

### Clang

```bat
clang c_core\rocket.c c_core\rocket_buffer.c desktop_demo\main.c -O2 -Wall -Wextra -std=c11 -o rocket_cli.exe
rocket_cli.exe 5
```

## iOS / macOS in Xcode

Requires Xcode 15 or later, and a minimum deployment target of iOS 16 or macOS 13. `ContentView.swift` uses `NavigationStack` (iOS 16, macOS 13) and the `#Preview` macro (Xcode 15), so older versions fail to compile.

Inside `apple_demo/RocketDemo/` you have the Swift files and bridge header. The quickest path is:

1. Create a new **App** in Xcode named `RocketDemo` using **SwiftUI**.
2. Add the Swift files from `apple_demo/RocketDemo/`.
3. Add these C files from `c_core/`:
   - `rocket.c`
   - `rocket.h`
   - `rocket_buffer.c`
   - `rocket_buffer.h`
4. Set the app target's **Objective-C Bridging Header** to:
   - `RocketDemo/RocketBridge.h`
5. In the app target's **General** settings, set **Minimum Deployments** to iOS 16.0 or later, macOS 13.0 or later, or both.
6. Build and run.

The app uses a slider so you can change rocket height live.

## Expected output

The renderer accepts heights 1–20. The CLI rejects values outside that range and arguments that are not plain decimal integers.

For height `5`, the renderer normalizes to even height `6`, matching the original Java behavior.

## Bare-metal later

To target a microcontroller later, keep `c_core/rocket.c` unchanged and swap the output callback for a UART transmit routine.
