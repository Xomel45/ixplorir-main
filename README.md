# ixplorir

A file manager for Windows and Linux with elevated privileges support.  
Designed to handle files and processes that resist normal deletion — locked files, protected processes, permission-restricted paths.

## Features

- Force-delete locked or permission-restricted files
- Terminate protected processes
- Modify file attributes regardless of ACL restrictions
- On Windows: communicates with `ixplorir-driver` for kernel-level operations
- On Linux: runs as root via `sudo`
- Borderless window with custom controls
- Vulkan-rendered UI (Dear ImGui)

## Requirements

| Platform | Requirement |
|---|---|
| Windows 10 1903+ | Run as Administrator, `ixplorir-driver` recommended |
| Linux (kernel 5.4+) | Run as root (`sudo ixplorir`) |

The app runs without the driver but will warn that kernel-level operations are unavailable.

## Building

### Linux (native)
```bash
cmake -B build
cmake --build build
```

### Windows (cross-compile from Linux via llvm-mingw)
```bash
cmake -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-mingw.cmake
cmake --build build-win
```

### Dependencies
Fetched automatically via CMake FetchContent:
- [GLFW 3.4](https://github.com/glfw/glfw)
- [volk](https://github.com/zeux/volk)
- [Dear ImGui v1.91.6](https://github.com/ocornut/imgui)

Vulkan SDK must be installed on the build system.

## Driver

Kernel-mode driver for Windows is maintained in a separate repository:  
[ixplorir-driver](https://github.com/Xomel45/ixplorir-driver)

Install from within ixplorir via Settings → Install Driver,  
or run `ixplorir-installer.exe` standalone.

## Authors

- **Xomelz** ([@Xomel45](https://github.com/Xomel45))
- **Claude** (Anthropic) — AI assistant

## License

This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.  
See [LICENSE](LICENSE) or https://mozilla.org/MPL/2.0/
