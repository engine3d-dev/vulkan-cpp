# Dynamic Rendering Local Read Demo

This demo walks you through how to use **dynamic rendering local read*, how to set up the vulkan-cpp API's to use local read API's.

Including how to execute them and set specific flags for enabling them.


## Enabling the `dynamic_rendering_local_read` Extension

To enable the feature extension, you can enable the extension by adding `vk::dynamic_rendering_local_read`.

As shown in the following:

```C++
vk::device_features device_features{
    ...
    vk::dynamic_rendering_local_read{
        {
        .dynamicRenderingLocalRead = true,
        .pushDescriptor = true,
        },
    },
};

vk::device_params logical_device_params = {
    // passing the entire feature pointer chain
    .features = device_features.data(),
    .queue_priorities = priorities,
    .extensions = extensions,
    .queue_family_index = 0,
};
```

## Dynamic Local Read Attachments

It is because you need to specify the way these attachments are read and write, these need to be passed prior to the pipeline creation.

**write_indices** and **read_indices**: Maps out the indices in the shader that is not read locally.

```C++
std::array<uint32_t, 1> write_indices = {
    VK_ATTACHMENT_UNUSED,
};

vk::rendering_input_attachment_index write_index = {
    .color_attachment_inputs = write_indices,
    .depth_attachment_input = VK_ATTACHMENT_UNUSED,
    .stencil_attachment_input = VK_ATTACHMENT_UNUSED,
};

std::array<uint32_t, 1> read_indices = {
    VK_ATTACHMENT_UNUSED,
};

vk::rendering_input_attachment_index read_index = {
    .color_attachment_inputs = read_indices,
    .depth_attachment_input = VK_ATTACHMENT_UNUSED,
    .stencil_attachment_input = VK_ATTACHMENT_UNUSED,
};

vk::pipeline_pararms pipeline_configuration = { ... };
vk::pipeline main_graphics_pipeline(
    logical_device, pipeline_configuration, write_index);
```

## Dynamic Local Read during Command Recording

Using `vk::image_layout::rendering_local_read` on attachments, switch indices between draw-calls and synchronize within a by-region barrier.

Followed by the **set_rendering_input_atachment_indices**.


Inside the recording `begin_rendering` and `end_rendering` call, you can switch attachments that act as shader inputs. Where the `vk::dependency_flags::region_bit` allows for specific reads to see prior written attachments.

* `set_rendering_input_attachment_indices(write)`: Tells the draw to write attachments without reading them as local inputs.
* `vk::dependency_flags::region_bit`: Scopes the synchronization to the current pixel/tile region rather than stalling the entire frame.
* `set_rendering_input_attachment_indices(read)`: Switches the next draw call to read those attachments locally as input attachments.

> ![TIP]
>  `set_rendering_input_attachment_indices` must be called in an active `begin_rendering` call or else that will cause validation layer errors to occur.


```C++
current.begin_rendering(begin_params);

// for dynamic_rendering_local_read
current.set_rendering_input_attachment_indices(write_index);

// ... binding

vk::v2::image_memory_barrier local_read_barrier{
    .image = gbuffer_image,
    .src_stage_mask = vk::v2::pipeline_stage_flags::color_attachment_output,
    .src_access_mask = vk::v2::access_flags::color_attachment_write_bit,
    .dst_stage_mask = vk::v2::pipeline_stage_flags::fragment_shaders_bit,
    .dst_access_mask = vk::v2::access_flags::input_attachment_read_bit,
    .old_layout = vk::image_layout::rendering_local_read,
    .new_layout = vk::image_layout::rendering_local_read,
    .subresource_range = { .aspect_mask = vk::image_aspect_flags::color_bit },
};
current.pipeline_barriers(std::views::single(local_read_barrier),
                          vk::dependency_flags::region_bit); // for dynamic_rendering_local_read

// for dynamic_rendering_local_read
current.set_rendering_input_attachment_indices(read_index);

current.end_rendering();
```

## Conclusion