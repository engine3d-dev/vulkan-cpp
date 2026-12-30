cmake_minimum_required(VERSION 4.5)
project(demos CXX)

function(helper_files)

endfunction()

build_demos_exe(
    DEMO_SOURCES
    1-instance/1-instance.cpp
    2-physical-device/2-physical-device.cpp
    3-logical-device/3-logical-device.cpp
    4-surface/4-surface.cpp
    5-swapchain/5-swapchain.cpp
    6-graphics-pipeline/6-graphics-pipeline.cpp
    7-vertex-buffer/7-vertex-buffer.cpp
    8-index-buffer/8-index-buffer.cpp
    9-uniforms/9-uniforms.cpp
    10-textures/10-textures.cpp
    11-depth-buffer/11-depth-buffer.cpp
    12-loading-models/12-loading-models.cpp
    13-skybox/13-skybox.cpp
    14-imgui/14-imgui.cpp
    15-dynamic-rendering/15-dynamic-rendering.cpp
    16-descriptor-indexing/16-descriptor-indexing.cpp
    17-buffer-device-address/17-buffer-device-address.cpp
    advance/debug/debug.cpp
    advance/push_descriptors/push_descriptors.cpp
    advance/dynamic_rendering_local_read/dynamic_rendering_local_read.cpp
    advance/descriptor_heaps/descriptor_heaps.cpp

    PACKAGES
    vulkan-cpp
    glfw3
    Vulkan
    glm
    stb
    tinyobjloader

    LINK_PACKAGES
    vulkan-cpp
    glfw
    Vulkan::Vulkan
    glm::glm
    stb::stb
    tinyobjloader
)

target_sources(10-textures PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/stb_image.cppm
)

target_sources(11-depth-buffer PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(12-loading-models PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(13-skybox PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    13-skybox/hdri_environment.cppm
    13-skybox/skybox.cppm
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(14-imgui PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(16-descriptor-indexing PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(17-buffer-device-address PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(dynamic_rendering_local_read PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(push_descriptors PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)

target_sources(descriptor_heaps PUBLIC
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES
    impl/obj_loader.cppm
    impl/stb_image.cppm
)