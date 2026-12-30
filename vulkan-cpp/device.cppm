module;

#include <vulkan/vulkan.h>
#include <span>

export module vk:device;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {
        /**
         * @name device
         * @brief represents a vulkan logical device
         */
        class device {
            struct queue_family {
                VkQueue graphics = nullptr;
                VkQueue compute = nullptr;
                VkQueue transfer = nullptr;
            };

        public:
            device(const VkPhysicalDevice& p_physical,
                   const device_params& p_config) {
                VkDeviceQueueCreateInfo device_queue_ci = {
                    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .queueFamilyIndex = p_config.queue_family_index,
                    .queueCount =
                      static_cast<uint32_t>(p_config.queue_priorities.size()),
                    .pQueuePriorities = p_config.queue_priorities.data(),
                };

                VkDeviceCreateInfo create_info = {
                    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
                    // .pNext = nullptr,
                    .pNext = p_config.features,
                    .flags = 0,
                    .queueCreateInfoCount = 1,
                    .pQueueCreateInfos = &device_queue_ci,
                    .enabledLayerCount = 0,
                    .ppEnabledLayerNames = nullptr,
                    .enabledExtensionCount =
                      static_cast<uint32_t>(p_config.extensions.size()),
                    .ppEnabledExtensionNames = p_config.extensions.data(),
                };

                VkPhysicalDeviceFeatures features;
                vkGetPhysicalDeviceFeatures(p_physical, &features);
                features.robustBufferAccess = false;
                create_info.pEnabledFeatures = &features;

                vk_check(
                  vkCreateDevice(p_physical, &create_info, nullptr, &m_device),
                  "vkCreateDevice");
            }

            [[nodiscard]] queue_family family() const { return m_queue_family; }

            void* map_memory(VkDeviceMemory p_device_memory,
                             uint64_t p_size_bytes,
                             uint32_t p_offset = 0) {
                void* mapped = nullptr;
                vk_check(vkMapMemory(m_device,
                                     p_device_memory,
                                     p_offset,
                                     p_size_bytes,
                                     0,
                                     &mapped),
                         "vkMapMemory");
                return mapped;
            }

            void unmap_memory(VkDeviceMemory p_device_memory) {
                vkUnmapMemory(m_device, p_device_memory);
            }

            void invalidate_mapped_memory_ranges(
              VkDeviceMemory p_device_memory,
              uint64_t p_offset = 0,
              uint64_t p_size = VK_WHOLE_SIZE) {
                VkMappedMemoryRange range = {
                    .sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE,
                    .pNext = nullptr,
                    .memory = p_device_memory,
                    .offset = p_offset,
                    .size = p_size,
                };

                vk_check(vkInvalidateMappedMemoryRanges(m_device, 1, &range),
                         "vkInvalidateMappedMemoryRanges");
            }

            void destruct() {
                if (m_device != nullptr) {
                    vkDestroyDevice(m_device, nullptr);
                }
            }

            void wait() { vkDeviceWaitIdle(m_device); }

            operator VkDevice() const { return m_device; }

            operator VkDevice() { return m_device; }

        private:
            VkDevice m_device = nullptr;
            queue_family m_queue_family{};
        };

    };
};