<div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=48&weight=700&duration=1&repeat=false&color=E5E7EB&center=true&vCenter=true&width=435&lines=vulkan-cpp" alt="vulkan-cpp" />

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

## Build the Demos

These demos are built altogether and can meant to represent a clear use of the vulkan-cpp wrapper API's in the format similar to the Vulkan tutorials. Walking you through each step for using any part of the vulkan-cpp API.

Each demo contains a README with instructions to walk you through to getting the demo code to work.

> [!NOTE]
> `build_type=Release` to build without debug symbols and with optimization
> `build_type=Debug` to build with debug symbols enabled
> `build_type=RelWithDebInfo` to build in release but with debug symbols enabled.
> `build_type=MinSizeRel` to build with minimal executable size.

```bash
conan atlas build demos -s build_type=Debug
```

## Running the Demos

The build directory will be located in the demo that you built.

Executable path will be as the following:

```bash
./demos/build/<build_type>/demo_exe
```

If the demo was built in **Debug** and executing demo 6:

```bash
./demos/build/Debug/6-graphics-pipeline
```