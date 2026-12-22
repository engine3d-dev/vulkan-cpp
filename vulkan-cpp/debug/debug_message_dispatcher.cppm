module;

#include <vulkan/vulkan.h>

#include <string>
#include <cstdint>
#include <bit>

export module vk:debug_message_dispatcher;

import :types;
import :debug_extension_loader;

export namespace vk::ext {

    class debug_message_dispatcher {
    public:
        debug_message_dispatcher(const VkDevice& p_device,
                                 ext::debug_extension_loader& p_loader)
          : m_device(p_device)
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
         * disp.set_object_name("Test Uniform", buffer, object_type::buffer);
         *
         * ```
         *
         * @return VK_SUCCESS if the function operation is successful
         *
         */
        VkResult set_object_name(const std::string& p_label,
                                 const VkBuffer& p_buffer,
                                 object_type p_obj_type) {
            auto exp = m_loader->set_debug_utils_object_name();
            auto vkSetDebugUtilsObjectNameEXT = exp.value();

            VkDebugUtilsObjectNameInfoEXT info{
                .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
                .pNext = nullptr,
                .objectType = static_cast<VkObjectType>(p_obj_type),
                .objectHandle = std::bit_cast<uint64_t>(p_buffer),
                .pObjectName = p_label.c_str(),
            };

            return vkSetDebugUtilsObjectNameEXT(m_device, &info);
        }

    private:
        VkDevice m_device = nullptr;
        ext::debug_extension_loader* m_loader = nullptr;
    };
};