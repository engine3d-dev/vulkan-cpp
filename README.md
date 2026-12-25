<div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=48&weight=700&duration=1&repeat=false&color=374151&center=true&vCenter=true&width=435&lines=vulkan-cpp" alt="vulkan-cpp" />

**Custom Vulkan wrapper built natively with C++20 modules and the LLVM Toolchain**

</div>

[![✅CI](https://github.com/engine3d-dev/vulkan-cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/engine3d-dev/vulkan-cpp/actions/workflows/ci.yml)
[![GitHub stars](https://img.shields.io/github/stars/engine3d-dev/vulkan-cpp.svg)](https://github.com/engine3d-dev/vulkan-cpp/stargazers)
[![GitHub forks](https://img.shields.io/github/forks/engine3d-dev/vulkan-cpp.svg)](https://github.com/engine3d-dev/vulkan-cpp/network)
[![GitHub issues](https://img.shields.io/github/issues/engine3d-dev/vulkan-cpp.svg)](https://github.com/engine3d-dev/vulkan-cpp/issues)

> [!TIP]
> Familarity with graphics APIs such as OpenGL, DirectX, or previous experiences in Vulkan is recommended.

## Getting Started

Before building the demos, make sure to check do the [getting started](https://engine3d-dev.github.io/0.1/getting_started) page beforehand.

## Demos Walkthrough

The demos show the usage of the `vulkan-cpp` wrapper APIs, walking step by step through core Vulkan workflows in a tutorial-style progression like the Vulkan tutorial. Each demo focuses on a specific concept and includes its own `README.md` which covers setup and expected behavior.

### Build Configurations

| Configuration | Description |
| :--- | :--- |
| **Debug** | Enables debug symbols with minimal or no optimization for step-through debugging and validation. |
| **Release** | Enables full optimizations without debug symbols. |
| **RelWithDebInfo** | Enables release-level optimizations while retaining debug symbols for profiling. |
| **MinSizeRel** | Optimizes for the smallest possible binary size. |

Build the demo targets with Conan:

```bash
conan atlas build demos -s build_type=Debug
```

### Running a Demo Executable

Binaries for the demos are outputted under `./demos/build/<build_type>/:

```
./demos/build/<build_type>/demo_exe
```

For example, to run demo 6 after compiling in Debug:

```bash
./demos/build/Debug/6-graphics-pipeline
```
