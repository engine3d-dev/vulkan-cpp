# Descriptor Heap Demo

This demo will be used to show how to use vulkan-cpp API's to use Vulkan descriptor heaps.

Descriptor heaps were designed to rethink how the descriptor system would work and to remove the need for descriptor sets, pools, and `vkAllocateDescriptorSet` calls. To treat them more as memory to the resources that are 1:1 to the corresponding resources defined in the shaders.

> [!IMPORTANT]
> `VK_KHR_descriptor_heap` is EXPERIMENTAL (`vk::ext::`), the wrapper, API, and cross-vendor support may still shift.

## Enable Logical Device Extension

To enable descriptor heaps, adjust the logical device extension to include `VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME`.

```C++
#if defined(__APPLE__)
    std::array<const char*, 3> extensions = {
        // ...
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
    };
#else
    std::array<const char*, 2> extensions = {
        // ...
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
    };
#endif
```

## Enable Descriptor Heap Feature

To enable the descriptor heap feature, you can also use the feature_trait.

Using `vk::descriptor_heaps` which is a wrapper to specify `VkPhysicalDeviceDescriptorHeapFeaturesEXT`.

```C++
vk::device_features device_features{
    // ...
    vk::descriptor_heaps{
        {
        .descriptorHeap = true,
        },
    },
};

vk::device_params logical_device_params = {
    .features = device_features.data(),
    // ...
};
```



## Setup Descriptor Heap for `vk::shader_resource`

Mapping out the layout of the binding lots within the shader and how the data you plan to transfer to the shader may be mapped.

```C++

const uint64_t image_descriptor_size = 32;

uint64_t imageHeapOffset = 0;
uint64_t samplerHeapOffset = 0;
std::array<vk::ext::shader_descriptor_and_binding_mapping, 1> set_and_binding_mappings = {
    // layout(set = 0, binding = 1) uniform sampler2D textures_array[];
    vk::ext::shader_descriptor_and_binding_mapping{
        .descriptor_set = 0,
        .first_binding = 1,
        .binding_count = 1,
        .resource_mask = vk::ext::spirv_resource_flags::combined_sampled_image_bit,
        .source = vk::ext::descriptor_mapping_source::heap_with_constant_offset,
        .source_data = {
            .constant_offset = {
                .heap_offset = static_cast<uint32_t>(imageHeapOffset),
                .heap_array_stride = static_cast<uint32_t>(image_descriptor_size),
                .sampler_heap_offset = static_cast<uint32_t>(samplerHeapOffset),
                .sampler_heap_array_stride = static_cast<uint32_t>(heap_properties.samplerDescriptorSize),
            },
        },
    },
};
```

Attach this to each `vk::shader_source` as this will chain those specification to the shader. Specifying what the layout sets and bindings, the data are going to be corresponding to.

```C++
vk::ext::shader_descriptor_and_binding_mapping_info descriptor_and_binding_mappings = {
    .mappings = set_and_binding_mappings,
};

// Loading graphics pipeline
std::array<vk::shader_source, 2> shader_sources = {
    vk::shader_source{
        // ....
        .next_ptr = nullptr, // has no set/bindings slots in vertex
    },
    vk::shader_source{
        // ....
        .next_ptr = &descriptor_and_binding_mappings,
    },
};

vk::shader_resource geometry_resource(logical_device, shader_sources);
```

## Enable Descriptor Heaps in `vk::pipeline_params`

Before we can treat the graphics pipeline without using the pipeline layout and descriptor set layouts, we must do a few things. Set `enable_descriptor_heaps` to true.

This will allow for the graphics pipeline to not rely on the `VkPipelineLayout` when we are using descriptor heaps.

```C++
vk::pipeline_params pipeline_configuration = {
    .use_render_pipeline = true,
    .enable_descriptor_heaps = true,
    // ...
};
```

## Creating Two `vk::buffer` for Descriptor Heap Usage

It is because when using descriptor heaps, you do not need to use descriptor sets. Descriptor heaps allow you to using buffer handles to perform operations that would have been normally done with traditional descriptor sets.

To demonstrate this, we create two buffer handles. Similar to how we create a buffer device address, except we add `vk::buffer_usage::descriptor_heap` to specify this is going to be used to reference to GPU resources as a descriptor heap handle as well.

```C++
vk::buffer_parameters heap_params = {
    .memory_mask = physical_device.memory_properties(
        vk::memory_property::host_visible_bit |
        vk::memory_property::host_coherent_bit),
    .usage = vk::buffer_usage::descriptor_heap_bit |
                vk::buffer_usage::shader_device_address_bit,
    .allocate_flags = vk::memory_allocate_flags::device_address_bit_khr,
};
vk::dyn::buffer descriptor_heap_buffer =
    vk::dyn::buffer(logical_device, resource_heap_size, heap_params);
vk::dyn::buffer sample_heap_buffer =
    vk::dyn::buffer(logical_device, sampler_heap_size, heap_params);
```

## Writing Sampler Descriptors

```C++
std::array<vk::sampler_info, 1> sampler_infos = {
    vk::sampler_info{
        .filter = {
            .min = VK_FILTER_LINEAR,
            .max = VK_FILTER_LINEAR,
        },
        .address_mode_u = vk::sampler_address_mode::repeat,
        .address_mode_v = vk::sampler_address_mode::repeat,
        .address_mode_w = vk::sampler_address_mode::repeat,
    },
};

std::array<vk::ext::host_address_range, 1> sampler_ranges = {
    vk::ext::host_address_range{
        .address = nullptr,
        .size    = heap_properties.samplerDescriptorSize,
    },
};

sample_heap_buffer.write_sampler_descriptors(sampler_infos, sampler_ranges);
```

## Write Resource Descriptors

Records what your image/buffer declarations are directly to your resource heap. In this heap setup, it is paired with the heap range and `sampleDescriptorSize` so each entry lands on a valid hardware-aligned slot.

```C++
std::array<vk::ext::resource_descriptor_info, 1> resource_descriptors = {
    vk::ext::resource_descriptor_info{
        .type = vk::descriptor_type::sampled_only_image,
        .data = {
            .image = {
                .flags = 0,
                .image =texture1.image(),
                .layout = vk::image_layout::shader_read_only_optimal,
                .view_type = VK_IMAGE_VIEW_TYPE_2D,
                .format = VK_FORMAT_R8G8B8A8_UNORM,
                .components = {},
                .aspect_flags = vk::image_aspect_flags::color_bit,
                .subresource_range = {
                    .aspect_mask = vk::image_aspect_flags::color_bit,
                },
            },
        },
    },
};
```

During staging, we pack multiple textures in the texture array and slices them into `res_slots`. Calling `write_resource_descriptors` to encode them before they are uploaded to the heap_buffer.

Then once we have those data set, we transfer the data over to GPU memory.

```C++
std::vector<std::byte> staging(image_descriptor_size);

std::array<std::span<std::byte>, 1> res_slots = {
    std::span<std::byte>(staging.data(), image_descriptor_size),
};

descriptor_heap_buffer.write_resource_descriptors<std::span<std::byte>>(
    resource_descriptors, res_slots);

descriptor_heap_buffer.transfer<std::byte>(staging, 0);
```

## Descriptor Heap Pushing Data

Similarily to push constants, this does similar while still using buffers, this uses descriptor heaps to send data that are small and constantly changing  directly in the command buffer's push data region. Instead of allocating descriptors or binding descriptor sets, we can directly push those data and write them like any other resource.

```C++
push_constant_data push = {
    .texture_index = 0,
    .global_ubo_addr = ubo_address,
};

current.push_data<push_constant_data>(push);
```

## Bind Resource Heap

Just like binding descriptors to traditional pipelines, `bind_resource_heap` attaches your buffer for your heap to the command buffer instead. Providing two things via `vk::ext::heap_info`.
* Heap Range: `address` and total `size` of the `descriptor_heap_buffer`.
* Reserving tail `reserved_range_offset` and `reserved_range_size`: Used for reserving reginos towards the end of the buffer, sized using `minResourceHeapReservedRange`.

```C++
const uint64_t res_size = descriptor_heap_buffer.size_bytes();
vk::ext::heap_info res_bind_heap = {
    .heap_range = {
        .address = descriptor_heap_buffer.get_device_address(),
        .size = res_size,
    },
    .reserve_range_offset = res_size - heap_properties.minResourceHeapReservedRange,
    .reserve_range_size = heap_properties.minResourceHeapReservedRange,
};
current.bind_resource_heap(res_bind_heap);
```