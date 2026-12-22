module;

#include <vulkan/vulkan.h>

#include <span>
#include <string>
#include <cstdint>
#include <bit>

export module vk:debug_message_dispatcher;

import :types;
import :instance_extension_loader;

export namespace vk::ext {

    class debug_message_dispatcher {
    public:
        debug_message_dispatcher(const VkInstance& p_instance,
                                 const VkDevice& p_device,
                                 ext::instance_extension_loader& p_loader)
          : m_instance(p_instance)
          , m_device(p_device)
          , m_loader(&p_loader) {}

        /**
         * @brief Assigns a debugging label to a buffer object that can be
         * viewed in a debugger tool like RenderDoc.
         *
         *
         * Usage Example:
         *
         * ```C++
         *
         * VkBuffer buffer = ...;
         *
         * ext::debug_message_dispatcher disp(logical_device, loader);
         * disp.set_object_name("Test Uniform", static_cast<uint64_t>(buffer),
         * object_type::buffer);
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
                .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
                .pNext = nullptr,
                .objectType = static_cast<VkObjectType>(p_obj_type),
                .objectHandle = p_object_handle,
                .pObjectName = p_label.c_str(),
            };

            return vkSetDebugUtilsObjectNameEXT(m_device, &info);
        }

        /**
         * @brief Attaches arbitrary debug data (as tags) to a Vulkan object for
         * tooling and diagnostics.
         *
         * Unlike human-readable labels, tags attach small structured metadata
         * such as asset IDs, allocator flags, or shader hashes, etc to be
         * handled via `vkSetDebugUtilsObjectTagEXT`.
         *
         * @tparam UType element type of the tag payload.
         * @param p_tag_name is the application-defined tag ID key for
         * identifying the payload.
         * @param p_object_handle is the Vulkan object handle converted to
         * `uint64_t`.
         * @param p_obj_type handles category matching via `p_object_handle`.
         * @param p_tag_payloads is a view of the bytes for the tag payloads;
         * copied synchronously during the call.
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
         * vk::ext::debug_message_dispatcher dispatcher(logical_device, loader);
         *
         * uint64_t tag_name = 1;
         * dispatcher.set_object_tag<payload>(tag_name,
         * bit_cast<uint64_t>(buffer), object_type::buffer);
         *
         * ```
         *
         *
         * @return `VK_SUCCESS` on success, or a Vulkan error code if loading or
         * submission fails.
         *
         */
        template<typename UType>
        VkResult set_object_tag(uint64_t p_tag_name,
                                uint64_t p_object_handle,
                                object_type p_obj_type,
                                std::span<const UType> p_tag_payloads = {}) {
            auto exp = m_loader->set_debug_object_tag();

            if (!exp.has_value()) {
                return exp.error();
            }

            auto vkSetDebugUtilsObjectTagEXT = exp.value();

            VkDebugUtilsObjectTagInfoEXT tag_info = {
                .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_TAG_INFO_EXT,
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
         * @brief Creates Vulkan debug utils messenger for receiving validation
         * and tooling callbacks.
         *
         * Queries `vkCreateDebugUtilsMessengerEXT` from the instance extension
         * loader, writing out to `p_out_messenger (VkDebugUtilsMessengerEXT)
         * handle.
         *
         * @param p_msg_utility sets severity flags, message-type masks, and
         * callback function pointer.
         * @param p_out_messenger is the output pointer receiving and created by
         * `VkDebugUtilsMessengerEXT`.
         * @param p_allocator is optional, for providing a custom Vulkan host
         * allocator.
         * @return `VK_SUCCESS` on creation, the loader's error on lookup
         * failure, or Vulkan error result.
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
         * dispatcher.create_debug_messenger(debug_msg_info, &messenger);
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
                .messageType = static_cast<VkDebugUtilsMessageTypeFlagsEXT>(
                  p_msg_utility.message_type),
                .pfnUserCallback = p_msg_utility.callback,
            };
            return vkCreateDebugUtilsMessengerEXT(
              m_instance, &debug_create_info, p_allocator, p_out_messenger);
        }

        /**
         *
         * @brief Destroys prior created Vulkan debug utils messenger handle.
         *
         * Is querying `vkDestroyDebugUtilsMessengerEXT` from instance extension
         * loader and releases `p_messenger` (VkDebugUtilsMessengerEXT) on the
         * VkInstance before the instance is released.
         *
         * @param p_messenger is the messenger handle to destroy.
         * @param p_allocator is optional, for custom Vulkan host allocators if
         * specified.
         * @return `VK_SUCCESS` if destruction was successful, otherwise the
         * loader returns a Vulkan error result on failure.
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

        // VkResult submit_debug_message() {
        //     auto exp = m_loader->destroy_debug_utils_messenger();

        //     if (!exp.has_value()) {
        //         return exp.error();
        //     }

        //     auto vkSubmitDebugUtilsMessageEXT = exp.value();
        //     return vkSubmitDebugUtilsMessageEXT();
        // }

    private:
        VkInstance m_instance = nullptr;
        VkDevice m_device = nullptr;
        ext::instance_extension_loader* m_loader = nullptr;
    };
};