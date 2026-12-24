## Debugging Labels Tutorial

This demo code shows how to setup `ext::instance_extension_loader` and `ext::debug_message_dispatcher` to inject and setup debuggin labels that can be viewed via RenderDoc. Here shows how to set them up through the vulkan-cpp API.

## Initialize `ext::instance_extension_loader` and `ext::debug_message_dispatcher`

You can make these calls after initializing the `vk::device`.

```C++
vk::ext::instance_extension_loader loader(api_instance);
    vk::ext::debug_message_dispatcher dispatcher(
      api_instance, logical_device, loader);
```

## Queue Debug Labels

These queue debug labels can be invoked after the queue has performed submission over to the GPU.

```C++
vk::debug_label queue_label = {
    .name = "PRESENTATION QUEUE LABEL",
    .color = { 0.f, 0.8f, 0.f, 1.f },
};
dispatcher.queue_begin_debug_label(presentation_queue, queue_label);

queue_label = {
    .name = "INSERT PRESENTATION QUEUE LABEL",
    .color = { 0.f, 0.f, 0.8f, 1.f },
};

dispatcher.queue_insert_debug_label(presentation_queue, queue_label);
dispatcher.queue_end_debug_label(presentation_queue);
```

## Command Buffer Debug Labels

These command debug labels allow to inject label strings associated with command buffers during their recording state.

```C++
vk::debug_label cmd_label = {
    .name = "COMMAND BUFFER DEBUG LABEL",
    .color = { 0.8f, 0.f, 0.f, 1.f },
};

vk::debug_label cmd_insert_label = {
    .name = "INSERTING COMMAND BUFFER DEBUG LABEL",
    .color = { 0.3f, 0.f, 0.f, 1.f },
};

dispatcher.cmd_begin_debug_label(current, cmd_label);
dispatcher.cmd_insert_debug_label(current, cmd_insert_label);
dispatcher.cmd_end_debug_label(current);
```