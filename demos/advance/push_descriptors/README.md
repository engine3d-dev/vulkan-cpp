## Push Descriptors Demo

In this tutorial demosntrates how to setup `VK_Descriptor_push_descriptors_khr`. This will use the same resources as demo 17, the difference is to using push descriptors instead of descriptor indexing.

## Enable Extensions

Before using push descriptors, make sure the extensions for your logical device have them enabled.

```C++
#if defined(__APPLE__)
    std::array<const char*, 3> extensions = {
        ...
        VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME,
    };
#else
    std::array<const char*, 2> extensions = {
        ...
        VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME,
    };
#endif
```


## Updating Descriptor Entries

Remove `vk::descriptor_bind_flags::variable_descriptor_count_bit` and `vk::descriptor_bind_flags::update_after_bind` as those are not needed to be specified for push descriptors.

```C++
std::vector<vk::descriptor_entry> entries_set1 = {
    vk::descriptor_entry{
        // layout (set = 0, binding = 1) uniform sampler2D textures[];
        .type = vk::descriptor_type::combined_image_sampler,
        .binding_point = {
            .binding = 1,
            .stage = vk::shader_stage::fragment,
        },
        .descriptor_count = 1,
        .flags = vk::descriptor_bind_flags::partially_bound_bit,
    }
};
```

## Update `vk::descriptor_layout`

When using push descriptors, you do not need to specify the descriptor counts as this is only when you are allocating for `VkDescriptorPool` and calling `vkAllocateDescriptorSets`.

By using push descriptors, you can completely ignore that parameter.

```C++
vk::descriptor_layout set1_layout = {
    .slot = 0,
    .max_sets = image_count,
    .entries = entries_set1,
    .descriptor_counts = {},
};
```

## Set `vk::descriptor_layout_flags::push_descriptor_Khr`

To skip descriptor pool and allocation for push descriptors, pass `vk::descriptor_layout_flags::push_descriptor_khr` instead of `update_after_pool`.

```C++
vk::descriptor_resource set1_resource(
      logical_device,
      set1_layout,
      vk::descriptor_layout_flags::update_after_bind_pool); // ADD
```

## Remove the descriptor update

If you have this `descriptor_resource::update` call, you can comment or remove that code since the set1_samples that normally will be updated are going to be pushed through the descriptors.

```C++
// set1_resource.update({}, set1_samples);
```

## Setting vk::write_image

Now, that the update call has been removed. You can make a small change and set the `dst_array_element` parameter.

```C++
std::array<vk::write_image_descriptor, 1> set1_samples = {
    vk::write_image_descriptor{
        .dst_binding = 1,
        .dst_array_element = 0, // Add
        .sample_images = samplers,
    }
};
```

## Push Descriptor Call during Command Recording

### Remove `vk::descriptor_resource::bind`

When using push descriptors, you do not need to bind the descriptors since the descriptor has not been allocated.

```C++
// current.bind_descriptors(main_graphics_pipeline.layout(),
//                          VK_PIPELINE_BIND_POINT_GRAPHICS,
//                          std::span<const VkDescriptorSet>(&set1, 1));
```

### Executing `push_descriptor` call
This step is quite simple to do, to push descriptors you just set the the parameters similarily how you would perform `bind_descriptors`.

```C++

current.push_descriptor(vk::pipeline_bind_point::graphics,
                        main_graphics_pipeline.layout(),
                        0,
                        set1_samples);
```
