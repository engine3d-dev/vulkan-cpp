module;

#include <vulkan/vulkan.h>
#include <span>
#include <vector>
#include <bit>
#include <limits>

export module vk:sample_image;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {
        class sample_image {
        public:
            sample_image() = default;
            sample_image(const VkDevice& p_device,
                         const image_params& p_image_params)
              : m_device(p_device) {
                construct(p_image_params);
            }

            sample_image(const VkDevice& p_device,
                         const VkImage& p_image,
                         const image_params& p_image_params)
              : m_device(p_device) {
                construct(p_image, p_image_params);
            }

            void construct(const image_params& p_image_params) {
                VkImageCreateInfo image_ci = {
                    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = p_image_params.image_flags,
                    .imageType = VK_IMAGE_TYPE_2D,
                    .format = p_image_params.format,
                    .extent = { .width = p_image_params.extent.width,
                                .height = p_image_params.extent.height,
                                .depth = 1, },
                    .mipLevels = p_image_params.mip_levels,
                    .arrayLayers = p_image_params.array_layers,
                    .samples = VK_SAMPLE_COUNT_1_BIT,
                    .tiling = VK_IMAGE_TILING_OPTIMAL,
                    .usage =
                      static_cast<VkImageUsageFlags>(p_image_params.usage),
                    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
                    .queueFamilyIndexCount = 0,
                    .pQueueFamilyIndices = nullptr,
                    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
                };

                vk_check(vkCreateImage(m_device, &image_ci, nullptr, &m_image),
                         "vkCreateImage");

                // get image memory requirements from physical device
                VkMemoryRequirements memory_requirements;
                vkGetImageMemoryRequirements(
                  m_device, m_image, &memory_requirements);

                uint32_t mapped_memory_requirements =
                  memory_requirements.memoryTypeBits &
                  p_image_params.memory_mask;

                // Retrieving the next available bits that have been mapped
                uint32_t memory_index = std::numeric_limits<uint32_t>::max();
                if (mapped_memory_requirements != 0) {
                    memory_index = std::countr_zero(mapped_memory_requirements);
                }
                else {
                    memory_index =
                      std::countr_zero(memory_requirements.memoryTypeBits);
                }

                // 4. Allocate info
                VkMemoryAllocateInfo memory_alloc_info = {
                    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
                    .pNext = nullptr,
                    .allocationSize = memory_requirements.size,
                    .memoryTypeIndex = memory_index
                };

                vk_check(
                  vkAllocateMemory(
                    m_device, &memory_alloc_info, nullptr, &m_device_memory),
                  "vkAllocateMemory");

                // Binding the image memory
                vk_check(
                  vkBindImageMemory(m_device, m_image, m_device_memory, 0),
                  "vkBindImageMemory");

                // Need to bind image view to the VkDeviceMemory for the VkImage
                // before using the VkImageView
                VkImageViewCreateInfo image_view_ci = {
                    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .image = m_image,
                    .viewType = p_image_params.view_type,
                    .format = p_image_params.format,
                    .components = {
                        .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .a = VK_COMPONENT_SWIZZLE_IDENTITY,
                    },
                    .subresourceRange = {
                        .aspectMask = static_cast<VkImageAspectFlags>(p_image_params.aspect_mask),
                        .baseMipLevel = p_image_params.subresource_range.base_mip_level,
                        .levelCount = p_image_params.subresource_range.level_count,
                        .baseArrayLayer = p_image_params.subresource_range.base_array_layer,
                        .layerCount = p_image_params.subresource_range.layer_count,
                    },
                };

                vk_check(vkCreateImageView(
                           m_device, &image_view_ci, nullptr, &m_image_view),
                         "vkCreateImage");

                // Create VkSampler handler
                VkSamplerCreateInfo sampler_info = {
                    .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .magFilter = p_image_params.range.min,
                    .minFilter = p_image_params.range.max,
                    .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
                    .addressModeU = static_cast<VkSamplerAddressMode>(
                      p_image_params.address_mode_u),
                    .addressModeV = static_cast<VkSamplerAddressMode>(
                      p_image_params.addrses_mode_v),
                    .addressModeW = static_cast<VkSamplerAddressMode>(
                      p_image_params.addrses_mode_w),
                    .mipLodBias = 0.0f,
                    .anisotropyEnable = false,
                    .maxAnisotropy = 1,
                    .compareEnable = false,
                    .compareOp = VK_COMPARE_OP_ALWAYS,
                    .minLod = 0.0f,
                    .maxLod = 0.0f,
                    .borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
                    .unnormalizedCoordinates = false
                };

                vk_check(
                  vkCreateSampler(m_device, &sampler_info, nullptr, &m_sampler),
                  "vkCreateSampler");
            }

            void construct(const VkImage& p_image,
                           const image_params& p_image_params) {
                m_image = p_image;

                VkImageViewCreateInfo image_view_ci = {
                    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .image = m_image,
                    .viewType = VK_IMAGE_VIEW_TYPE_2D,
                    .format = p_image_params.format,
                    .components = {
                        .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                        .a = VK_COMPONENT_SWIZZLE_IDENTITY,
                    },
                    .subresourceRange = {
                        .aspectMask = static_cast<VkImageAspectFlags>(p_image_params.subresource_range.aspect_mask),
                        .baseMipLevel = p_image_params.subresource_range.base_mip_level,
                        .levelCount = p_image_params.subresource_range.level_count,
                        .baseArrayLayer = p_image_params.subresource_range.base_array_layer,
                        .layerCount = p_image_params.subresource_range.layer_count,
                    },
                };

                vk_check(vkCreateImageView(
                           m_device, &image_view_ci, nullptr, &m_image_view),
                         "vkCreateImage");

                // Create VkSampler handler
                VkSamplerCreateInfo sampler_info = {
                    .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
                    .pNext = nullptr,
                    .flags = 0,
                    .magFilter = p_image_params.range.min,
                    .minFilter = p_image_params.range.max,
                    .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
                    .addressModeU = static_cast<VkSamplerAddressMode>(
                      p_image_params.address_mode_u),
                    .addressModeV = static_cast<VkSamplerAddressMode>(
                      p_image_params.addrses_mode_v),
                    .addressModeW = static_cast<VkSamplerAddressMode>(
                      p_image_params.addrses_mode_w),
                    .mipLodBias = 0.0f,
                    .anisotropyEnable = false,
                    .maxAnisotropy = 1,
                    .compareEnable = false,
                    .compareOp = VK_COMPARE_OP_ALWAYS,
                    .minLod = 0.0f,
                    .maxLod = 0.0f,
                    .borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
                    .unnormalizedCoordinates = false
                };

                vk_check(
                  vkCreateSampler(m_device, &sampler_info, nullptr, &m_sampler),
                  "vkCreateSampler");

                m_only_destroy_image_view = true;
            }

            [[nodiscard]] VkSampler sampler() const { return m_sampler; }

            [[nodiscard]] VkImageView image_view() const {
                return m_image_view;
            }

            void destruct() {
                if (m_image_view != nullptr) {
                    vkDestroyImageView(m_device, m_image_view, nullptr);
                }

                // Boolean check is to make sure we might only want
                // to destroy vk::sample_image resources.

                // Example of this is the swapchain may pass in
                // its images and we should only destruct the VkImageView
                // and not the swapchain's images directly
                if (m_image != nullptr and !m_only_destroy_image_view) {
                    vkDestroyImage(m_device, m_image, nullptr);
                }

                if (m_sampler != nullptr) {
                    vkDestroySampler(m_device, m_sampler, nullptr);
                }

                if (m_device_memory != nullptr) {
                    vkFreeMemory(m_device, m_device_memory, nullptr);
                }
            }

            operator VkImage() const { return m_image; }

            operator VkImage() { return m_image; }

        private:
            bool m_only_destroy_image_view = false;
            VkDevice m_device = nullptr;
            VkImage m_image = nullptr;
            VkImageView m_image_view = nullptr;
            VkSampler m_sampler = nullptr;
            VkDeviceMemory m_device_memory = nullptr;
        };
    };
};