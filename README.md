# Prism-Lib

OpenGL project using GLFW + GLAD + GLM. Built with Clang, no vcpkg —
just CMake's `find_package` (GLFW) + a vendored GLAD loader + FetchContent (GLM),
so the same `CMakeLists.txt` works unmodified on Windows and Linux.

## Setup — Windows (MSYS2 CLANG64)

1. Open the **MSYS2 CLANG64** shell (not MSYS2 MSYS / UCRT64 / MINGW64 — must be CLANG64).
2. Install dependencies:
   ```bash
   pacman -S mingw-w64-clang-x86_64-cmake \
             mingw-w64-clang-x86_64-ninja \
             mingw-w64-clang-x86_64-glfw \
             mingw-w64-clang-x86_64-clang
   ```
3. From the CLANG64 shell, in the project folder:
   ```bash
   cmake --preset windows-clang64
   cmake --build --preset windows-clang64
   ```
4. Run it:
   ```bash
   ./build/windows-clang64/PrismLib.exe
   ```

> Build from the MSYS2 CLANG64 shell every time (not a regular PowerShell/cmd
> window) so `clang`/`clang++`/`ninja` resolve correctly on PATH.

## Setup — Linux

```bash
sudo apt install clang cmake ninja-build libglfw3-dev   # Debian/Ubuntu
# or: sudo pacman -S clang cmake ninja glfw              # Arch

cmake --preset linux-clang
cmake --build --preset linux-clang
./build/linux-clang/PrismLib
```

## What's vendored vs. fetched vs. system

| Dep  | Source                                          |
|------|--------------------------------------------------|
| GLFW | system package (pacman / apt) via `find_package` |
| GLAD | vendored in `vendor/glad/` (generated, OpenGL 3.3 core, no extensions) |
| GLM  | fetched automatically via CMake `FetchContent`    |

Expected output on success:
```
OpenGL version: 3.3.0 ...
GLM test vec: (1, 2, 3)
```
