module;

#include <vulkan/vulkan.h>
#include <filesystem>
#include <print>
#include <span>
#include <vector>
#include <expected>

export module vk:utilities;

import :types;

export namespace vk {
    inline namespace v6 {

        void vk_check(const VkResult& p_result, const std::string& p_name) {
            if (p_result != VK_SUCCESS) {
                std::println("{} VkResult returned: {}",
                             p_name,
                             static_cast<int>(p_result));
            }
        }

        /**
         * We shift 32-bits to the high 32-bits for the old layout and OR the
         * new layout lsb 32-bits additional to the shifted 32-bits
         *
         * This is to ensure the image layouts do not overlap and can be used to
         * directly jump to set specific image loyouts rather then doing an
         * if-statement originally to check for that
         */
        constexpr uint64_t encode_imag_layout(VkImageLayout p_old,
                                              VkImageLayout p_new) {
            // Shift the old_layout into the high 32 bits, and combine with
            // new_layout in the low 32 bits.
            return (static_cast<uint64_t>(p_old) << 32) |
                   static_cast<uint64_t>(p_new);
        }

        /**
         * @brief Queries and populates an array using the two-call pattern.
         *
         * Used to avoid manual two-call function boilerplate
         *
         * @tparam T Element type of `results`
         * @tparam F Callable returning `VkResult`.
         * @tparam Ts Prefxi arguments passed before `&count` and
         * `results.data()`.
         *
         * @param f Vulkan function
         * @param init Fills values passed to `results.resize(count, init)`.
         * @param ts Prefix arguments forwarded to `f` (like VkInstance)
         *
         * @return Elements written by f.
         * @throws std::runtime_error If `err` is non-zero once exited from the
         * loop.
         *
         */
        template<typename T, typename F, typename... Ts>
        std::expected<std::vector<T>, VkResult> query(F&& f,
                                                      T init,
                                                      Ts&&... ts) {
            uint32_t count = 32;
            uint32_t max_iterations = 5;
            uint32_t iteration_count = 0;
            std::vector<T> results;
            VkResult err = VK_INCOMPLETE;

            while (err == VK_INCOMPLETE and iteration_count < max_iterations) {
                count *= 2;
                results.resize(count, init);
                err = f(ts..., &count, results.data());
                results.resize(count);
                iteration_count++;
            }

            if (err) {
                return std::unexpected(err);
            }

            return results;
        }

        /**
         * @brief Turns span of elements of type T into a raw pointer and
         * byte-length window for the host address to be aware about.
         *
         * It does not copy or own the data, so memory must be valid and mapped
         * until GPU call finishes.
         *
         * Skips alignment or slot-stride checks, letting the layout correctness
         * be up to the caller.
         *
         */
        template<typename T>
        ext::host_address_range to_host_range(std::span<T> p_data) {
            return ext::host_address_range{
                .address = reinterpret_cast<void*>(p_data.data()),
                .size = p_data.size_bytes(),
            };
        }

        /**
         * Retrieves the first slot from the list of slots, returning an empty
         * range if there are none.
         *
         * NEver merges or checks later slots, therefore you need to bind
         * multiple slots you must specify each of those slots and how those
         * will be mapped.
         *
         */
        template<typename Byte>
            requires(std::is_same_v<std::remove_cv_t<Byte>, std::byte>)
        ext::host_address_range to_host_range(
          std::span<const std::span<Byte>> p_slots) {
            if (p_slots.empty()) {
                return {};
            }
            const auto& slot = p_slots.front();
            return ext::host_address_range{
                .address = static_cast<void*>(slot.data()),
                .size = slot.size_bytes(),
            };
        }

        VkSemaphore create_semaphore(const VkDevice& p_device) {
            // creating semaphores
            VkSemaphoreCreateInfo semaphore_ci = {
                .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
                .pNext = nullptr,
                .flags = 0
            };

            VkSemaphore semaphore;
            vk_check(
              vkCreateSemaphore(p_device, &semaphore_ci, nullptr, &semaphore),
              "vkCreateSemaphore");
            return semaphore;
        }

        bool has_depth_specified(image_layout p_layout) {
            if (p_layout == image_layout::depth_stencil_optimal) {
                return true;
            }

            if (p_layout == image_layout::depth_stencil_read_only_optimal) {
                return true;
            }
            return false;
        }

        int bytes_per_texture_format(VkFormat p_format) {
            switch (p_format) {
                case VK_FORMAT_R8_SINT:
                case VK_FORMAT_R8_UNORM:
                    return 1;
                case VK_FORMAT_R16_SFLOAT:
                    return 2;
                case VK_FORMAT_R16G16_SFLOAT:
                case VK_FORMAT_B8G8R8A8_UNORM:
                case VK_FORMAT_R8G8B8A8_UNORM:
                    return 4;
                case VK_FORMAT_R16G16B16A16_SFLOAT:
                    return 4 * sizeof(uint16_t);
                case VK_FORMAT_R32G32B32A32_SFLOAT:
                    return 4 * sizeof(float);
                case VK_FORMAT_R8G8B8A8_SRGB:
                    return 4 * sizeof(uint8_t);
                default:
                    return 0;
            }

            return 0;
        }

        bool has_stencil_attachment(VkFormat p_format) {
            return ((p_format == VK_FORMAT_D32_SFLOAT_S8_UINT) ||
                    (p_format == VK_FORMAT_D24_UNORM_S8_UINT));
        }

        /**
         * @brief Used to convert a given set of types T into chunks of bytes.
         *
         * This is used for the vulkan-cpp API's that expect to take in a
         * span<const uint8_t> to transfer data over to the Vulkan C API, that
         * expects a void*.
         */
        template<typename T>
        std::span<uint8_t> to_bytes(T p_data) {
            return std::span<uint8_t>(reinterpret_cast<uint8_t*>(&p_data),
                                      sizeof(p_data));
        }

        /**
         * @brief Bitwise OR Overloads Adapters
         *
         * These operator overloads allow for `enum class`'s which are strongly
         * typed to be temporarily truncates the types to their original type.
         *
         * Performing bitwise OR operation to those particular enum class types
         * that can perform those operations.
         *
         */
        inline memory_property operator|(memory_property p_lhs,
                                         memory_property p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<memory_property>;
            return static_cast<memory_property>(static_cast<T>(p_lhs) |
                                                static_cast<T>(p_rhs));
        }

        inline buffer_usage operator|(buffer_usage p_lhs, buffer_usage p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<buffer_usage>;
            return static_cast<buffer_usage>(static_cast<T>(p_lhs) |
                                             static_cast<T>(p_rhs));
        }

        inline image_usage operator|(image_usage p_lhs, image_usage p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<image_usage>;
            return static_cast<image_usage>(static_cast<T>(p_lhs) |
                                            static_cast<T>(p_rhs));
        }

        inline image_aspect_flags operator|(image_aspect_flags p_lhs,
                                            image_aspect_flags p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<image_aspect_flags>;
            return static_cast<image_aspect_flags>(static_cast<T>(p_lhs) |
                                                   static_cast<T>(p_rhs));
        }

        inline descriptor_bind_flags operator|(descriptor_bind_flags p_lhs,
                                               descriptor_bind_flags p_rhs) {
            using T = std::underlying_type_t<descriptor_bind_flags>;
            return static_cast<descriptor_bind_flags>(static_cast<T>(p_lhs) |
                                                      static_cast<T>(p_rhs));
        }

        inline shader_stage operator|(shader_stage p_lhs, shader_stage p_rhs) {
            using T = std::underlying_type_t<shader_stage>;
            return static_cast<shader_stage>(static_cast<T>(p_lhs) |
                                             static_cast<T>(p_rhs));
        }

        inline v2::pipeline_stage_flags operator|(
          v2::pipeline_stage_flags p_lhs,
          v2::pipeline_stage_flags p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<v2::pipeline_stage_flags>;
            return static_cast<v2::pipeline_stage_flags>(static_cast<T>(p_lhs) |
                                                         static_cast<T>(p_rhs));
        }

        inline v2::access_flags operator|(v2::access_flags p_lhs,
                                          v2::access_flags p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<v2::access_flags>;
            return static_cast<v2::access_flags>(static_cast<T>(p_lhs) |
                                                 static_cast<T>(p_rhs));
        }

        inline descriptor_layout_flags operator|(
          descriptor_layout_flags p_lhs,
          descriptor_layout_flags p_rhs) {
            // Lets us truncate the underlying type of the enum (class) to allow
            // it to be bitwise OR'd
            using T = std::underlying_type_t<descriptor_layout_flags>;
            return static_cast<descriptor_layout_flags>(static_cast<T>(p_lhs) |
                                                        static_cast<T>(p_rhs));
        }

    }; // end of version namespace
};