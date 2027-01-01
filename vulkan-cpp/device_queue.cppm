module;

#include <vulkan/vulkan.h>
#include <span>
#include <vector>

export module vk:device_queue;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {
        /**
         * @name
         * @brief Represents a queue part of a specific logical device created
         */
        class device_queue {
        public:
            device_queue() = default;

            device_queue(const VkDevice& p_device,
                         const queue_params& p_params) {
                vkGetDeviceQueue(
                  p_device, p_params.family, p_params.index, &m_queue_handler);
            }

            void wait_idle() { vkQueueWaitIdle(m_queue_handler); }

            /**
             *
             * @brief Performs queue submission without timeline semaphore
             * support.
             *
             */
            void submit(std::span<const VkCommandBuffer> p_commands,
                        std::span<const VkSemaphore> p_waits = {},
                        std::span<const VkSemaphore> p_signals = {},
                        pipeline_stage_flags p_flags =
                          pipeline_stage_flags::color_attachment_output) {
                VkPipelineStageFlags flags =
                  static_cast<VkPipelineStageFlags>(p_flags);
                VkSubmitInfo submit_info = {
                    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
                    .pNext = nullptr,
                    .waitSemaphoreCount = static_cast<uint32_t>(p_waits.size()),
                    .pWaitSemaphores = p_waits.data(),
                    .pWaitDstStageMask = &flags,
                    .commandBufferCount =
                      static_cast<uint32_t>(p_commands.size()),
                    .pCommandBuffers = p_commands.data(),
                    .signalSemaphoreCount =
                      static_cast<uint32_t>(p_signals.size()),
                    .pSignalSemaphores = p_signals.data(),
                };

                vk_check(
                  vkQueueSubmit(m_queue_handler, 1, &submit_info, nullptr),
                  "vkQueueSubmit");
            }

            /**
             * @brief Performs queue submissions with timeline semaphore support
             *
             * Requires VkPhysicalDeviceSynchronization2Features to be enabled.
             *
             */
            void submit2(std::span<const VkCommandBuffer> p_commands,
                         std::span<const semaphore_submit_info> p_waits = {},
                         std::span<const semaphore_submit_info> p_signals = {},
                         submit_flags p_flags = submit_flags::none) {

                std::vector<VkCommandBufferSubmitInfo> command_infos;
                command_infos.reserve(p_commands.size());

                std::vector<VkSemaphoreSubmitInfo> wait_semaphores;
                wait_semaphores.reserve(p_waits.size());

                for (size_t i = 0; i < p_waits.size(); i++) {
                    const auto wait_info = p_waits[i];
                    VkSemaphoreSubmitInfo wait = {
                        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
                        .pNext = nullptr,
                        .semaphore = wait_info.semaphore,
                        .value = wait_info.value,
                        .stageMask = static_cast<VkPipelineStageFlags2>(
                          wait_info.stage_mask),
                        .deviceIndex = wait_info.device_index,
                    };
                    wait_semaphores.emplace_back(wait);
                }

                std::vector<VkSemaphoreSubmitInfo> signal_semaphores;
                signal_semaphores.reserve(p_signals.size());

                for (size_t i = 0; i < p_signals.size(); i++) {
                    const auto signal_info = p_signals[i];
                    VkSemaphoreSubmitInfo signal = {
                        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
                        .pNext = nullptr,
                        .semaphore = signal_info.semaphore,
                        .value = signal_info.value,
                        .stageMask = static_cast<VkPipelineStageFlags2>(
                          signal_info.stage_mask),
                        .deviceIndex = signal_info.device_index,
                    };
                    signal_semaphores.emplace_back(signal);
                }

                for (uint32_t i = 0; i < command_infos.size(); i++) {
                    command_infos[i] = {
                        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
                        .commandBuffer = p_commands[i],
                    };
                }

                VkSubmitInfo2 submit_info = {
                    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
                    .pNext = nullptr,
                    .waitSemaphoreInfoCount =
                      static_cast<uint32_t>(wait_semaphores.size()),
                    .pWaitSemaphoreInfos = wait_semaphores.data(),
                    .signalSemaphoreInfoCount =
                      static_cast<uint32_t>(signal_semaphores.size()),
                    .pSignalSemaphoreInfos = signal_semaphores.data(),
                };

                if (p_flags != submit_flags::none) {
                    submit_info.flags = static_cast<VkSubmitFlags>(p_flags);
                }

                vk_check(
                  vkQueueSubmit2(m_queue_handler, 1, &submit_info, nullptr),
                  "vkQueueSubmit2");
            }

            [[nodiscard]] bool alive() const { return m_queue_handler; }

            operator VkQueue() const { return m_queue_handler; }

            operator VkQueue() { return m_queue_handler; }

        private:
            VkQueue m_queue_handler = nullptr;
        };
    };
};