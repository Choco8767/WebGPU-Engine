# WebGPU Engine

A C++ game engine / rendering sandbox built with [WebGPU](https://www.w3.org/TR/webgpu/) (via [Dawn](https://dawn.googlesource.com/dawn)), [SDL3](https://wiki.libsdl.org/SDL3/FrontPage), [flecs](https://www.flecs.dev/flecs/), and [GLM](https://github.com/g-truc/glm).

## Prerequisites

The following tools are required on all platforms:

- Git – for cloning the repository and for vcpkg.
- CMake (3.36+) – build system generator.
- vcpkg – C/C++ package manager used to install dependencies (`dawn`, `flecs`, `glm`, `sdl3`).
- Ninja – build tool (the included CMake presets use the Ninja generator).
- A C/C++ compiler with C++20 support.

### Recommended toolchain by platform

| Platform | Recommended compiler | Notes |
|----------|----------------------|-------|
| Windows | MSVC (Visual Studio 2022 / Build Tools) | Install the "Desktop development with C++" workload. The Windows presets use `cl.exe`. Run commands from a Developer Command Prompt (or a shell where the MSVC environment is initialized). |
| Linux | GCC (g++ 12+) or Clang | Install your distro's build essentials plus Ninja and CMake. |
| macOS | Apple Clang (Xcode Command Line Tools) | Install with `xcode-select --install`. Also install Ninja and CMake (e.g. via Homebrew). |

### vcpkg setup

If you don't already have vcpkg installed:

```bash
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
```

Bootstrap vcpkg:

- Windows (PowerShell/CMD):
  ```powershell
  .\bootstrap-vcpkg.bat
  ```
- Linux / macOS:
  ```bash
  ./bootstrap-vcpkg.sh
  ```

Then set the `VCPKG_ROOT` environment variable to your vcpkg directory (the CMake presets rely on it):

- Windows (PowerShell):
  ```powershell
  $env:VCPKG_ROOT = "C:\path\to\vcpkg"
  ```
- Linux / macOS (bash/zsh):
  ```bash
  export VCPKG_ROOT=/path/to/vcpkg
  ```

## Clone the Repository

```bash
git clone https://github.com/Choco8767/WebGPU-Engine
cd GRAPHICS-WebGPU-Engine
```

## Configure, Build, and Run

The project includes CMake presets in `CMakePresets.json`. Pick the preset that matches your platform and configuration.

### Windows (MSVC)

Run these commands from a Developer Command Prompt for VS 2022 (or any shell with the MSVC x64 environment loaded):

```powershell
# Configure
cmake --preset x64-windows-debug

# Build
cmake --build --preset x64-windows-debug
```

Run the app:

```powershell
.\out\build\x64-windows-debug\Engine.exe
```

For a release build, use `x64-windows-release`:

```powershell
cmake --preset x64-windows-release
cmake --build --preset x64-windows-release
.\out\build\x64-windows-release\Engine.exe
```

### Linux

```bash
# Configure
cmake --preset x64-linux-debug

# Build
cmake --build --preset x64-linux-debug
```

Run the app:

```bash
./out/build/x64-linux-debug/Engine
```

For a release build, use `x64-linux-release`:

```bash
cmake --preset x64-linux-release
cmake --build --preset x64-linux-release
./out/build/x64-linux-release/Engine
```

### macOS

Make sure Xcode Command Line Tools are installed (`xcode-select --install`), and that CMake/Ninja are available on your `PATH`.

```bash
# Configure
cmake --preset x64-macos-debug

# Build
cmake --build --preset x64-macos-debug
```

Run the app:

```bash
./out/build/x64-macos-debug/Engine
```

For a release build, use `x64-macos-release`:

```bash
cmake --preset x64-macos-release
cmake --build --preset x64-macos-release
./out/build/x64-macos-release/Engine
```

> Apple Silicon note: The provided presets target `x64-osx`. On Apple Silicon Macs, you can configure manually with the `arm64-osx` triplet:
>
> ```bash
> cmake -S . -B out/build/arm64-macos-debug -G Ninja \
>   -DCMAKE_BUILD_TYPE=Debug \
>   -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
>   -DVCPKG_TARGET_TRIPLET=arm64-osx \
>   -DVCPKG_INSTALLED_DIR="$(pwd)/out/vcpkg_installed"
> cmake --build out/build/arm64-macos-debug
> ./out/build/arm64-macos-debug/Engine
> ```

## Manual configure (any platform)

If you prefer not to use a preset, you can configure manually. Make sure `VCPKG_ROOT` is set and pick the appropriate vcpkg triplet for your platform (for example `x64-windows`, `x64-linux`, `x64-osx`, or `arm64-osx`):

```bash
cmake -S . -B out/build/<build-dir> -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_TARGET_TRIPLET=<triplet>
cmake --build out/build/<build-dir>
```

## Project dependencies

Dependencies are managed via `vcpkg.json`:

- [Dawn](https://dawn.googlesource.com/dawn) (WebGPU implementation)
- [SDL3](https://wiki.libsdl.org/SDL3/FrontPage)
- [flecs](https://www.flecs.dev/flecs/)
- [GLM](https://github.com/g-truc/glm)

## License

This project is licensed under the GNU Affero General Public License v3.0 (AGPL-3.0). See [`LICENSE`](LICENSE) for details.
