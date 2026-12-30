module;

#include <vulkan/vulkan.h>
#include <cstdint>
#include <expected>

export module vk:instance_extension_loader;

export namespace vk {

    inline namespace v6 {
        namespace ext {

            /**
             *
             * @brief Responsibility for this class is to load in external
             * functions that are not available in the core Vulkan API's.
             *
             * These are functions that require vkGetInstanceProcAddr to
             * externally invoke specific extension API's.
             *
             */
            class instance_extension_loader {
            public:
                instance_extension_loader(const VkInstance& p_instance)
                  : m_instance(p_instance) {}

                /**
                 * @brief Assigns a humean-readable debug name to a Vulkan
                 * object handle.
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * vk::ext::debug_extension_loader loader(api_instance,
                 * logical_device);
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
                 * @return VkResult on failure of initializaiton, returns
                 * function pointer if successful.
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
                 *
                 * @brief Attaches an arbitrary binary tag to a Vulkan object
                 * handle.
                 *
                 */
                std::expected<PFN_vkSetDebugUtilsObjectTagEXT, VkResult>
                set_debug_object_tag() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkSetDebugUtilsObjectTagEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkSetDebugUtilsObjectTagEXT"));
                }

                /**
                 * @brief Creates a debug messenger callback for
                 * validation/tooling messages.
                 */
                std::expected<PFN_vkCreateDebugUtilsMessengerEXT, VkResult>
                create_debug_utils_messenger() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkCreateDebugUtilsMessengerEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkCreateDebugUtilsMessengerEXT"));
                }

                /**
                 *
                 * @brief Destroys a previously created debug messenger.
                 *
                 */
                std::expected<PFN_vkDestroyDebugUtilsMessengerEXT, VkResult>
                destroy_debug_utils_messenger() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<
                      PFN_vkDestroyDebugUtilsMessengerEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkDestroyDebugUtilsMessengerEXT"));
                }

                /**
                 *
                 * @brief Injects a debug message into messengers from the
                 * application code.
                 *
                 */
                std::expected<PFN_vkSubmitDebugUtilsMessageEXT, VkResult>
                submit_debug_utils_message() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkSubmitDebugUtilsMessageEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkSubmitDebugUtilsMessageEXT"));
                }

                /**
                 *
                 * @brief Pushes a debug label onto a queue's label stack.
                 *
                 */
                std::expected<PFN_vkQueueBeginDebugUtilsLabelEXT, VkResult>
                queue_begin_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkQueueBeginDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkQueueBeginDebugUtilsLabelEXT"));
                }

                /**
                 *
                 * @brief Pops the most recent debug label from the queue's
                 * label stack.
                 *
                 */
                std::expected<PFN_vkQueueEndDebugUtilsLabelEXT, VkResult>
                queue_end_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkQueueEndDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkQueueEndDebugUtilsLabelEXT"));
                }

                /**
                 *
                 * @brief Inserts a single non-scoped label marker into a queue
                 *
                 */
                std::expected<PFN_vkQueueInsertDebugUtilsLabelEXT, VkResult>
                queue_insert_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<
                      PFN_vkQueueInsertDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkQueueInsertDebugUtilsLabelEXT"));
                }

                /**
                 *
                 * @brief Opens a nested debug label region inside a command
                 * buffer
                 *
                 */
                std::expected<PFN_vkCmdBeginDebugUtilsLabelEXT, VkResult>
                cmd_begin_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkCmdBeginDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkCmdBeginDebugUtilsLabelEXT"));
                }

                /**
                 *
                 * Closes the current debug label region inside a command
                 * buffer.
                 *
                 */
                std::expected<PFN_vkCmdEndDebugUtilsLabelEXT, VkResult>
                cmd_end_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkCmdEndDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkCmdEndDebugUtilsLabelEXT"));
                }

                /**
                 *
                 * @brief Inserts a single non-scoped label marker into a
                 * command buffer.
                 *
                 */
                std::expected<PFN_vkCmdInsertDebugUtilsLabelEXT, VkResult>
                cmd_insert_debug_utils_label() {
                    if (m_instance == nullptr) {
                        return std::unexpected(VK_ERROR_INITIALIZATION_FAILED);
                    }

                    return reinterpret_cast<PFN_vkCmdInsertDebugUtilsLabelEXT>(
                      vkGetInstanceProcAddr(m_instance,
                                            "vkCmdInsertDebugUtilsLabelEXT"));
                }

                /**
                 * @brief Sets up a specific function using
                 * vkGetInstanceProcAddress
                 *
                 *
                 * Usage Example:
                 *
                 * ```C++
                 *
                 * vk::ext::debug_extension_loader loader(api_instance,
                 * logical_device);
                 *
                 * // Sets up the API for "vkSetDebugUtilsObjectNameEXT" to be
                 * called
                 * loader.set_extension_type<PFN_vkSetDebugUtilsObjectNameEXT,
                 * "vkSetDebugUtilsObjectNameEXT">();
                 *
                 * ```
                 *
                 */
                template<typename VkType, const char* PFNLabel>
                VkType set_extension_type() {
                    return reinterpret_cast<VkType>(
                      vkGetInstanceProcAddr(m_instance, PFNLabel));
                }

            private:
                VkInstance m_instance = nullptr;
            };
        };
    };
};