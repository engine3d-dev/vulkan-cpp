module;

#include <vulkan/vulkan.h>
#include <vector>
#include <stdexcept>
#include <span>

export module vk:physical_device;

import :utilities;
import :types;

export namespace vk {
    inline namespace v6 {
        class physical_device {
        public:
            physical_device() =
              delete ("Not allowed constructing empty vk::physical_device");

            physical_device(const VkPhysicalDevice& p_physical)
              : m_physical_device(p_physical) {}

            ~physical_device() = default;

            /**
             * @brief reports the properties of this specific physical device
             *
             * @return VkPhysicalDeviceProperties of the selected physical
             * device
             */
            [[nodiscard]] VkPhysicalDeviceProperties properties() const {
                VkPhysicalDeviceProperties device_properties;
                vkGetPhysicalDeviceProperties(m_physical_device,
                                              &device_properties);

                return device_properties;
            }

            [[nodiscard]] VkPhysicalDeviceProperties2 properties(
              const v2::physical_device_properties& p_properties) {
                VkPhysicalDeviceProperties2 properties = {
                    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
                    .pNext = p_properties.next_ptr,
                };
                vkGetPhysicalDeviceProperties2(m_physical_device, &properties);

                return properties;
            }

            /**
             * @brief Query for properties for queues for you specific physical
             * device.
             */
            [[nodiscard]] std::span<const VkQueueFamilyProperties>
            queue_family_properties() {
                uint32_t queue_family_count = 0;
                vkGetPhysicalDeviceQueueFamilyProperties(
                  m_physical_device, &queue_family_count, nullptr);

                m_queue_family_properties.resize(queue_family_count);

                vkGetPhysicalDeviceQueueFamilyProperties(
                  m_physical_device,
                  &queue_family_count,
                  m_queue_family_properties.data());

                return m_queue_family_properties;
            }

            //! @return true if physical device is valid
            [[nodiscard]] bool alive() const { return m_physical_device; }

            /**
             * @brief Checks if the surface has presentation supported
             *
             * @param p_surface to perform presentation supported check on.
             * @param p_queue_index to specify the queue family index to check
             * presentation is supported.
             *
             * @return true if presentation supported, otherwise false
             *
             *
             * Example:
             *
             * ```C++
             *
             * vk::physical_device physical_device = ...;
             * vk::surface surface = ...;
             *
             * bool is_present_supported =
             * physical_device.is_present_supported(surface);
             *
             * if(is_present_supported) { ... }
             *
             * ```
             */
            [[nodiscard]] uint32_t is_present_supported(
              const VkSurfaceKHR& p_surface,
              uint32_t p_queue_index = 0) const {
                uint32_t is_compatible = false;
                for (const auto& queue_family : m_queue_family_properties) {
                    vk_check(
                      vkGetPhysicalDeviceSurfaceSupportKHR(m_physical_device,
                                                           p_queue_index,
                                                           p_surface,
                                                           &is_compatible),
                      "vkGetPhysicalDeviceSurfaceSupportKHR");
                }

                return is_compatible;
            }

            [[nodiscard]] uint32_t memory_properties(
              memory_property p_property_required) const {
                allocation_params return_params = {};

                VkPhysicalDeviceMemoryProperties memory_properties;
                vkGetPhysicalDeviceMemoryProperties(m_physical_device,
                                                    &memory_properties);

                uint32_t mask = 0;
                for (uint32_t i = 0; i < memory_properties.memoryTypeCount;
                     i++) {
                    auto type_flags =
                      memory_properties.memoryTypes[i].propertyFlags;

                    if ((type_flags & p_property_required) ==
                        p_property_required) {
                        mask |= ((1 << i));
                    }
                }
                return mask;
            }

            /**
             * @brief Requests the depth format from the physical device
             *
             * @param p_format_supported are the arbitrary depth format
             * selections to select if either are available.
             * @return the format that is the one of the requested depth
             * formats.
             */
            [[nodiscard]] VkFormat request_depth_format(
              std::span<const format> p_format_supported) {

                return request_formats(
                  p_format_supported,
                  VK_IMAGE_TILING_OPTIMAL,
                  VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);
            }

            /**
             * @brief Requests for compatible formats to select
             *
             * @param p_tiling is selecting arrangements of the data format
             * @param p_feature_flag is the bitmask selection for the image
             * format
             */
            [[nodiscard]] VkFormat request_formats(
              std::span<const format> p_format_supported,
              uint32_t p_tiling,
              uint32_t p_feature_flag) {
                VkFormat format = VK_FORMAT_UNDEFINED;
                VkImageTiling tiling = static_cast<VkImageTiling>(p_tiling);
                VkFormatFeatureFlags feature_flag =
                  static_cast<VkFormatFeatureFlags>(p_feature_flag);

                for (uint32_t i = 0; i < p_format_supported.size(); i++) {
                    VkFormat current =
                      static_cast<VkFormat>(p_format_supported[i]);
                    VkFormatProperties format_properties;
                    vkGetPhysicalDeviceFormatProperties(
                      m_physical_device, current, &format_properties);

                    switch (tiling) {
                        case VK_IMAGE_TILING_LINEAR:
                            if (format_properties.linearTilingFeatures &
                                feature_flag) {
                                format = current;
                            }
                            break;
                        case VK_IMAGE_TILING_OPTIMAL:
                            if (format_properties.optimalTilingFeatures &
                                feature_flag) {
                                format = current;
                            }
                            break;
                        default:
                            break;
                    }
                }

                return format;
            }

            [[nodiscard]] surface_params request_surface(
              const VkSurfaceKHR& p_surface,
              uint32_t p_format = VK_FORMAT_B8G8R8A8_SRGB,
              uint32_t p_colorspace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                surface_params surface_properties{};
                vk_check(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
                           m_physical_device,
                           p_surface,
                           &surface_properties.capabilities),
                         "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");

                uint32_t format_count = 0;
                std::vector<VkSurfaceFormatKHR> formats;
                vk_check(
                  vkGetPhysicalDeviceSurfaceFormatsKHR(
                    m_physical_device, p_surface, &format_count, nullptr),
                  "vkGetPhysicalDeviceSurfaceFormatsKHR");

                formats.resize(format_count);

                vk_check(vkGetPhysicalDeviceSurfaceFormatsKHR(m_physical_device,
                                                              p_surface,
                                                              &format_count,
                                                              formats.data()),
                         "vkGetPhysicalDeviceSurfaceFormatsKHR");

                // These are format and colorspaces selected by the user.
                VkFormat selected_format = static_cast<VkFormat>(p_format);
                VkColorSpaceKHR color_space =
                  static_cast<VkColorSpaceKHR>(p_colorspace);

                for (const auto& format : formats) {
                    if (format.format == selected_format &&
                        format.colorSpace == color_space) {
                        surface_properties.format = format;
                    }
                }

                if (surface_properties.format.format == VK_FORMAT_UNDEFINED) {
                    surface_properties.format = formats[0];
                }

                // Requesting the image size based on the surface capabilitie
                surface_properties.image_size =
                  request_surface_image_size(surface_properties.capabilities);
                return surface_properties;
            }

            operator VkPhysicalDevice() { return m_physical_device; }

            operator VkPhysicalDevice() const { return m_physical_device; }

        private:
            uint32_t request_surface_image_size(
              const VkSurfaceCapabilitiesKHR& p_capabilities) {
                uint32_t requested_images = p_capabilities.minImageCount + 1;

                uint32_t final_image_count = 0;

                if ((p_capabilities.maxImageCount > 0) and
                    (requested_images > p_capabilities.maxImageCount)) {
                    final_image_count = p_capabilities.maxImageCount;
                }
                else {
                    final_image_count = requested_images;
                }

                return final_image_count;
            }

        private:
            VkPhysicalDevice m_physical_device = nullptr;
            std::vector<VkQueueFamilyProperties> m_queue_family_properties;
            queue_indices m_queue_family_indices{};
        };
    };
};