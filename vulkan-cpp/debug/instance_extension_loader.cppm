module;

#include <vulkan/vulkan.h>
#include <cstdint>
#include <expected>

export module vk:instance_extension_loader;

export namespace vk::ext {

    /**
     *
     * @brief Responsibility for this class is to load in external functions
     * that are not available in the core Vulkan API's.
     *
     * These are functions that require vkGetInstanceProcAddr to externally invoke
     * specific extension API's.
     *
     */
    class instance_extension_loader {
    public:
        instance_extension_loader(const VkInstance& p_instance)
          : m_instance(p_instance){}

        /**
         * @brief Sets up Debug Utils Object Name
         *
         * This allows to assign a debugging label corresponding to specific
         * objects.
         *
         *
         * Usage Example:
         *
         * ```C++
         *
         * vk::ext::debug_extension_loader loader(api_instance, logical_device);
         *
         * // expected<T, VkResult>
         * auto exp = loader.set_debug_utils_object_name();
         * if(!exp.has_value()) {
         *    if(exp.error() == VK_ERROR_INITIALIZED_FAILED) {
         *       // Initialization error occurred
         *    }
         * }
         *
         * // If successful use the type T
         *
         * ```
         *
         *
         * @return VkResult on failure of initializaiton, returns function
         * pointer if successful.
         */
        std::expected<PFN_vkSetDebugUtilsObjectNameEXT, VkResult>
        set_debug_utils_object_name() {
            if (m_instance == nullptr) {
                return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
            }

            return reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
              vkGetInstanceProcAddr(m_instance,
                                    "vkSetDebugUtilsObjectNameEXT"));
        }

        /**
         * @brief Sets up a specific function using vkGetInstanceProcAddress
         *
         *
         * Usage Example:
         *
         * ```C++
         *
         * vk::ext::debug_extension_loader loader(api_instance, logical_device);
         *
         * // Sets up the API for "vkSetDebugUtilsObjectNameEXT" to be called
         * loader.set_extension_type<PFN_vkSetDebugUtilsObjectNameEXT,
         * "vkSetDebugUtilsObjectNameEXT">();
         *
         * ```
         *
         */
        template<typename VkType, const char* ULabel>
        VkType set_extension_type() {
            return reinterpret_cast<VkType>(
              vkGetInstanceProcAddr(m_instance, ULabel));
        }

    private:
        VkInstance m_instance = nullptr;
    };
};