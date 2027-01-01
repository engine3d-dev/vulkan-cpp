module;

#include <vulkan/vulkan.h>

#include <span>
#include <string>
#include <cstdint>
#include <bit>
#include <vector>
#include <iterator>
#include <algorithm>

export module vk:debug_message_dispatcher;

import :types;
import :instance_extension_loader;

export namespace vk {
    inline namespace v6 {
        namespace ext {

            class debug_message_dispatcher {
            public:
                debug_message_dispatcher(const VkInstance& p_instance,
                                         const VkDevice& p_device,
                                         instance_extension_loader& p_loader)
                  : m_instance(p_instance)
                  , m_device(p_device)
                  , m_loader(&p_loader) {}

                /**
                 * @brief Assigns a debugging label to a buffer object that can
                 * be viewed in a debugger tool like RenderDoc.
                 *
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * VkBuffer buffer = ...;
                 *
                 * ext::debug_message_dispatcher disp(logical_device, loader);
                 * disp.set_object_name("Test Uniform",
                 * static_cast<uint64_t>(buffer), object_type::buffer);
                 *
                 * ```
                 *
                 * @return VK_SUCCESS if the function operation is successful
                 *
                 */
                VkResult set_object_name(const std::string& p_label,
                                         uint64_t p_object_handle,
                                         object_type p_obj_type) {
                    auto exp = m_loader->set_debug_utils_object_name();

                    if (!exp.has_value()) {
                        return exp.error();
                    }

                    auto vkSetDebugUtilsObjectNameEXT = exp.value();

                    VkDebugUtilsObjectNameInfoEXT info{
                        .sType =
                          VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
                        .pNext = nullptr,
                        .objectType = static_cast<VkObjectType>(p_obj_type),
                        .objectHandle = p_object_handle,
                        .pObjectName = p_label.c_str(),
                    };

                    return vkSetDebugUtilsObjectNameEXT(m_device, &info);
                }

                /**
                 * @brief Attaches arbitrary debug data (as tags) to a Vulkan
                 * object for tooling and diagnostics.
                 *
                 * Unlike human-readable labels, tags attach small structured
                 * metadata such as asset IDs, allocator flags, or shader
                 * hashes, etc to be handled via `vkSetDebugUtilsObjectTagEXT`.
                 *
                 * @tparam UType element type of the tag payload.
                 * @param p_tag_name is the application-defined tag ID key for
                 * identifying the payload.
                 * @param p_object_handle is the Vulkan object handle converted
                 * to `uint64_t`.
                 * @param p_obj_type handles category matching via
                 * `p_object_handle`.
                 * @param p_tag_payloads is a view of the bytes for the tag
                 * payloads; copied synchronously during the call.
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * struct payload {
                 *    uint32_t asset_id=0;
                 *    uint32_t flags = 0;
                 * };
                 *
                 * std::array<payload, 1> payloads = {
                 *    payload{
                 *       .asset_id = 123,
                 *       .flags = 1u
                 *    },
                 * };
                 *
                 * VkBuffer buffer = ...;
                 *
                 * vk::ext::debug_message_dispatcher dispatcher(logical_device,
                 * loader);
                 *
                 * uint64_t tag_name = 1;
                 * dispatcher.set_object_tag<payload>(tag_name,
                 * bit_cast<uint64_t>(buffer), object_type::buffer);
                 *
                 * ```
                 *
                 *
                 * @return `VK_SUCCESS` on success, or a Vulkan error code if
                 * loading or submission fails.
                 *
                 */
                template<typename UType>
                VkResult set_object_tag(
                  uint64_t p_tag_name,
                  uint64_t p_object_handle,
                  object_type p_obj_type,
                  std::span<const UType> p_tag_payloads = {}) {
                    auto exp = m_loader->set_debug_object_tag();

                    if (!exp.has_value()) {
                        return exp.error();
                    }

                    auto vkSetDebugUtilsObjectTagEXT = exp.value();

                    VkDebugUtilsObjectTagInfoEXT tag_info = {
                        .sType =
                          VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_TAG_INFO_EXT,
                        .pNext = nullptr,
                        .objectType = static_cast<VkObjectType>(p_obj_type),
                        .objectHandle = p_object_handle,
                        .tagName = p_tag_name,
                        .tagSize = p_tag_payloads.size_bytes(),
                        .pTag = p_tag_payloads.data(),
                    };

                    return vkSetDebugUtilsObjectTagEXT(m_device, &tag_info);
                }

                /**
                 *
                 * @brief Creates Vulkan debug utils messenger for receiving
                 * validation and tooling callbacks.
                 *
                 * Queries `vkCreateDebugUtilsMessengerEXT` from the instance
                 * extension loader, writing out to `p_out_messenger
                 * (VkDebugUtilsMessengerEXT) handle.
                 *
                 * @param p_msg_utility sets severity flags, message-type masks,
                 * and callback function pointer.
                 * @param p_out_messenger is the output pointer receiving and
                 * created by `VkDebugUtilsMessengerEXT`.
                 * @param p_allocator is optional, for providing a custom Vulkan
                 * host allocator.
                 * @return `VK_SUCCESS` on creation, the loader's error on
                 * lookup failure, or Vulkan error result.
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * vk::debug_message_utility debug_msg_info = {
                 *   .severity = vk::message::verbose,
                 *   .message_type = vk::debug::validation,
                 *   .callback = debug_callback,
                 * };
                 *
                 *
                 * vk::ext::debug_message_dispatcher dispatcher = ...;
                 *
                 * VkDebugUtilsMessengerEXT messenger = nullptr;
                 * dispatcher.create_debug_messenger(debug_msg_info,
                 * &messenger);
                 *
                 * ```
                 *
                 */
                VkResult create_debug_messenger(
                  const debug_message_utility& p_msg_utility,
                  VkDebugUtilsMessengerEXT* p_out_messenger,
                  const VkAllocationCallbacks* p_allocator = nullptr) {
                    auto exp = m_loader->create_debug_utils_messenger();

                    if (!exp.has_value()) {
                        return exp.error();
                    }

                    auto vkCreateDebugUtilsMessengerEXT = exp.value();

                    VkDebugUtilsMessengerCreateInfoEXT debug_create_info = {
                        .sType =
                          VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
                        .messageSeverity =
                          static_cast<VkDebugUtilsMessageSeverityFlagsEXT>(
                            p_msg_utility.severity),
                        .messageType =
                          static_cast<VkDebugUtilsMessageTypeFlagsEXT>(
                            p_msg_utility.message_type),
                        .pfnUserCallback = p_msg_utility.callback,
                    };
                    return vkCreateDebugUtilsMessengerEXT(m_instance,
                                                          &debug_create_info,
                                                          p_allocator,
                                                          p_out_messenger);
                }

                /**
                 *
                 * @brief Destroys prior created Vulkan debug utils messenger
                 * handle.
                 *
                 * Is querying `vkDestroyDebugUtilsMessengerEXT` from instance
                 * extension loader and releases `p_messenger`
                 * (VkDebugUtilsMessengerEXT) on the VkInstance before the
                 * instance is released.
                 *
                 * @param p_messenger is the messenger handle to destroy.
                 * @param p_allocator is optional, for custom Vulkan host
                 * allocators if specified.
                 * @return `VK_SUCCESS` if destruction was successful, otherwise
                 * the loader returns a Vulkan error result on failure.
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * vk::debug_message_utility debug_msg_info = {
                 *   .severity = vk::message::verbose,
                 *   .message_type = vk::debug::validation,
                 *   .callback = debug_callback,
                 * };
                 *
                 *
                 * vk::ext::debug_message_dispatcher dispatcher = ...;
                 *
                 * // .. created/used debug messenger
                 *
                 * dispatcher.destroy_debug_messenger(&messenger);
                 *
                 * ```
                 *
                 */
                void destroy_debug_messenger(
                  VkDebugUtilsMessengerEXT p_messenger,
                  const VkAllocationCallbacks* p_allocator = nullptr) {
                    auto exp = m_loader->destroy_debug_utils_messenger();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkDestroyDebugUtilsMessengerEXT = exp.value();

                    return vkDestroyDebugUtilsMessengerEXT(
                      m_instance, p_messenger, p_allocator);
                }

                /**
                 *
                 * @brief Submits an application-level diagnostic message
                 * through Vulkan's debug messenger pipeline.
                 *
                 * Keeps custom warnings, assertinos, and engine events on the
                 * same filtering and log path as validation layers, with queue,
                 * command-buffer, and object context to shoiw where it
                 * occurred. No-ops if the extension is not loaded.
                 *
                 * @param p_severity is the severe filter level for this message
                 * @param p_message_type is the category mask (general,
                 * validation, performance).
                 * @param p_callback_data stores message, ID, and related labels
                 * or objects.
                 *
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * ext::debug_mesage_dispatcher dispatcher = ...;
                 *
                 *
                 * debug_messenger_callback_data callback_data = {
                 *    .name = "APP_CUSTOM_EVENT",
                 *    .message_id = 2098,
                 *    .message = "Some Vulkan message from callback data!",
                 * };
                 *
                 * dispatcher.submit_debug_message(message::warning,
                 * debug::general, callback_data);
                 *
                 * ```
                 *
                 */
                void submit_debug_message(
                  vk::message p_severity,
                  vk::debug p_message_type,
                  const debug_messenger_callback_data& p_callback_data) {
                    auto exp = m_loader->submit_debug_utils_message();

                    if (!exp.has_value()) {
                        return;
                    }

                    std::vector<VkDebugUtilsLabelEXT> debug_utils_labels;
                    debug_utils_labels.reserve(
                      p_callback_data.queue_labels.size());

                    std::transform(
                      p_callback_data.queue_labels.begin(),
                      p_callback_data.queue_labels.end(),
                      std::back_inserter(debug_utils_labels),
                      [](const auto& cmd_label) {
                          // Assigning Parameters
                          return VkDebugUtilsLabelEXT{
                              .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                              .pNext = nullptr,
                              .pLabelName = cmd_label.name.c_str(),
                              .color = { cmd_label.color[0],
                                         cmd_label.color[1],
                                         cmd_label.color[2],
                                         cmd_label.color[3] },
                          };
                      });

                    std::vector<VkDebugUtilsLabelEXT> cmd_buffer_labels;
                    cmd_buffer_labels.reserve(
                      p_callback_data.cmd_buf_labels.size());

                    std::transform(
                      p_callback_data.cmd_buf_labels.begin(),
                      p_callback_data.cmd_buf_labels.end(),
                      std::back_inserter(cmd_buffer_labels),
                      [](const auto& cmd_label) {
                          // Assigning Parameters
                          return VkDebugUtilsLabelEXT{
                              .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                              .pNext = nullptr,
                              .pLabelName = cmd_label.name.c_str(),
                              .color = { cmd_label.color[0],
                                         cmd_label.color[1],
                                         cmd_label.color[2],
                                         cmd_label.color[3] },
                          };
                      });

                    std::vector<VkDebugUtilsObjectNameInfoEXT> objects;
                    objects.reserve(p_callback_data.objects.size());

                    for (const auto& object : p_callback_data.objects) {
                        objects.emplace_back(
                          VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
                          nullptr,
                          static_cast<VkObjectType>(object.object_type),
                          object.object_handle,
                          object.name.data());
                    }

                    VkDebugUtilsMessengerCallbackDataEXT callback_data = {
                        .sType =
                          VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CALLBACK_DATA_EXT,
                        .pNext = nullptr,
                        .flags = 0,
                        .pMessageIdName = p_callback_data.name.data(),
                        .messageIdNumber = p_callback_data.message_id,
                        .pMessage = p_callback_data.message.data(),
                        .queueLabelCount =
                          static_cast<uint32_t>(debug_utils_labels.size()),
                        .pQueueLabels = debug_utils_labels.data(),
                        .cmdBufLabelCount =
                          static_cast<uint32_t>(cmd_buffer_labels.size()),
                        .pCmdBufLabels = cmd_buffer_labels.data(),
                        .objectCount = static_cast<uint32_t>(objects.size()),
                        .pObjects = objects.data(),
                    };

                    auto vkSubmitDebugUtilsMessageEXT = exp.value();
                    vkSubmitDebugUtilsMessageEXT(
                      m_instance,
                      static_cast<VkDebugUtilsMessageSeverityFlagBitsEXT>(
                        p_severity),
                      static_cast<VkDebugUtilsMessageTypeFlagsEXT>(
                        p_message_type),
                      &callback_data);
                }

                /**
                 *
                 * @brief Starts a named label, color-coded debug region on a
                 * Vulkan queue submission timeline.
                 *
                 * Group of subsequent queue submission (such as
                 * `vkQueueSubmit`) under one label so GPU profilers and
                 * validation logs show which stage ran, while safetly no-oping
                 * if the extension was not loaded.
                 *
                 * Must be paired with `query_end_debug_label` on the same
                 * queue.
                 *
                 * @param p_queue is the queue whose label stack receives the
                 * new region.
                 * @param p_label is the human-readable text aand RGBA color for
                 * that specific region
                 *
                 */
                void queue_begin_debug_label(const VkQueue& p_queue,
                                             const debug_label& p_label) {
                    auto exp = m_loader->queue_begin_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkQueueBeginDebugUtilsLabelEXT = exp.value();

                    VkDebugUtilsLabelEXT debug_label = {
                        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                        .pNext = nullptr,
                        .pLabelName = p_label.name.c_str(),
                        .color = { p_label.color[0],
                                   p_label.color[1],
                                   p_label.color[2],
                                   p_label.color[3] },
                    };

                    vkQueueBeginDebugUtilsLabelEXT(p_queue, &debug_label);
                }

                /**
                 *
                 * @brief Ends the most recently started debug region on a
                 * Vulkan queue.
                 *
                 * Pops the queue's label stack to balance earlier
                 * `queue_begin_debug_label` call, preserving the stack for
                 * validation layers and tooling; no operation is extension not
                 * loaded.
                 *
                 * @param p_queue is the queue whose active label region is
                 * being closed.
                 *
                 */
                void queue_end_debug_label(const VkQueue& p_queue) {
                    auto exp = m_loader->queue_end_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkQueueEndDebugUtilsLabelEXT = exp.value();

                    vkQueueEndDebugUtilsLabelEXT(p_queue);
                }

                /**
                 *
                 * @brief Inserts a debug marker onto a Vulkan queue's timeline.
                 *
                 * Marks specific moments between queue submission without
                 * pushing or popping a region on the queue label stack, helping
                 * correlate events in profilers and logs.
                 *
                 * No operation is performed if this extension has not been
                 * loaded.
                 *
                 * @param p_queue is the queue receiving the marker.
                 * @param p_label is to specify the text and RGBA color for the
                 * marker.
                 *
                 */
                void queue_insert_debug_label(const VkQueue& p_queue,
                                              const debug_label& p_label) {
                    auto exp = m_loader->queue_insert_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkQueueInsertDebugUtilsLabelEXT = exp.value();

                    VkDebugUtilsLabelEXT debug_label = {
                        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                        .pNext = nullptr,
                        .pLabelName = p_label.name.c_str(),
                        .color = { p_label.color[0],
                                   p_label.color[1],
                                   p_label.color[2],
                                   p_label.color[3] },
                    };
                    return vkQueueInsertDebugUtilsLabelEXT(p_queue,
                                                           &debug_label);
                }

                /**
                 *
                 * @brief Starts the debug region while recording a command
                 * buffer
                 *
                 * Groups subsequeny draw, dispatch, or transfer commands under
                 * a single label so validation or GPU profilers logs show which
                 * pass recorded them.
                 *
                 * @param p_command is the command buffer receiving this debug
                 * label.
                 * @param p_label is what stores the label name and color-coded
                 * associated with that label.
                 *
                 */
                void cmd_begin_debug_label(const VkCommandBuffer& p_command,
                                           const debug_label& p_label) {
                    auto exp = m_loader->cmd_begin_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkCmdBeginDebugUtilsLabelEXT = exp.value();

                    VkDebugUtilsLabelEXT debug_label = {
                        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                        .pNext = nullptr,
                        .pLabelName = p_label.name.c_str(),
                        .color = { p_label.color[0],
                                   p_label.color[1],
                                   p_label.color[2],
                                   p_label.color[3] },
                    };
                    vkCmdBeginDebugUtilsLabelEXT(p_command, &debug_label);
                }

                /**
                 *
                 * @brief Ends the most recently started debug region in a
                 * command buffer.
                 *
                 * Pops the command buffer label stack to preserve an earlier
                 * `cmd_begin_debug_label` call, keeping nesting valid for
                 * validation layers and frame captures.
                 *
                 * @param p_command is the command buffer whose active label
                 * region is being closed.
                 *
                 */
                void cmd_end_debug_label(const VkCommandBuffer& p_command) {
                    auto exp = m_loader->cmd_end_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    auto vkCmdEndDebugUtilsLabelEXT = exp.value();

                    vkCmdEndDebugUtilsLabelEXT(p_command);
                }

                /**
                 *
                 * @brief Inserts a single debug marker into a command buffer.
                 *
                 * Marks a specific moment inside a recording before a barrier
                 * or dispatch without popping a region on the label stack.
                 *
                 * @param p_command is the command buffer receiving this debug
                 * label.
                 * @param p_label is what stores the label name and color-coded
                 * associated with that label.
                 */
                void cmd_insert_debug_label(const VkCommandBuffer& p_command,
                                            const debug_label& p_label) {
                    auto exp = m_loader->cmd_insert_debug_utils_label();

                    if (!exp.has_value()) {
                        return;
                    }

                    VkDebugUtilsLabelEXT debug_label = {
                        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT,
                        .pNext = nullptr,
                        .pLabelName = p_label.name.c_str(),
                        .color = { p_label.color[0],
                                   p_label.color[1],
                                   p_label.color[2],
                                   p_label.color[3] },
                    };

                    auto vkCmdInsertDebugUtilsLabelEXT = exp.value();
                    vkCmdInsertDebugUtilsLabelEXT(p_command, &debug_label);
                }

            private:
                VkInstance m_instance = nullptr;
                VkDevice m_device = nullptr;
                instance_extension_loader* m_loader = nullptr;
            };

        };
    };
};