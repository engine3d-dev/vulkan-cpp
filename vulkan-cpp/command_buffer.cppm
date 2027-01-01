module;

#include <span>
#include <vulkan/vulkan.h>
#include <vector>
#include <unordered_map>

export module vk:command_buffer;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {
        struct command_inherit_info {
            VkRenderPass renderpass = nullptr;
            uint32_t subpass_index = 0;
            VkFramebuffer framebuffer = nullptr;
        };

        /**
         * @brief vk::command_buffer is an abstraction around the
         * VkCommandBuffer.
         *
         * vk::command_buffer can be represented as a VkCommandBuffer
         * if the user decides to use the raw Vulkan API.
         *
         */
        class command_buffer {
        public:
            command_buffer() = default;
            command_buffer(const VkDevice& p_device,
                           const command_params& p_enumerate_command_info)
              : m_device(p_device) {
                VkCommandPoolCreateInfo pool_ci = {
                    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                    .pNext = nullptr,
                    // .flags =
                    // (VkCommandPoolCreateFlags)p_enumerate_command_info.pool_flag,
                    .flags = static_cast<VkCommandPoolCreateFlags>(
                      p_enumerate_command_info.flags),
                    .queueFamilyIndex = p_enumerate_command_info.queue_index
                };

                vk_check(vkCreateCommandPool(
                           m_device, &pool_ci, nullptr, &m_command_pool),
                         "vkCreateCommandPool");

                vkCmdPushDataEXT = reinterpret_cast<PFN_vkCmdPushDataEXT>(
                  vkGetDeviceProcAddr(m_device, "vkCmdPushDataEXT"));

                VkCommandBufferAllocateInfo command_buffer_alloc_info = {
                    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
                    .pNext = nullptr,
                    .commandPool = m_command_pool,
                    .level = static_cast<VkCommandBufferLevel>(
                      p_enumerate_command_info.levels),
                    .commandBufferCount = 1
                };

                vk_check(vkAllocateCommandBuffers(m_device,
                                                  &command_buffer_alloc_info,
                                                  &m_command_buffer),
                         "vkAllocateCommandBuffers");
            }

            /**
             *
             * @brief Begin operation for GPU-specific work and where it is
             * defined. A common GPU workflow is queueing up tasks, in this case
             * commands.
             *
             * @param p_usage are flags to specify recording behavior
             * - ::one_time_submit: commands recorded once, then reset.
             * - ::simultaneous_use: Commands that can be re-submitted while
             * still running.
             *
             * @param p_inherit_info are used for command buffers specified as
             * secondary
             * - .renderpass: Inheriting renderpass handle from primary command.
             * - .framebuffer: Inherit the "image" target from primary command.
             *
             * The CPU cannot directly offload tasks to the GPU, therefore this
             * must be represented using command buffers which are queue'd up
             * during recording states of the command buffer.
             *
             * @brief Additional Considerations:
             * - Command buffer must be in 'initial' or 'executable' state
             * before calling .begin/end. You cannot call `begin()` on a buffer
             * that is already recording.
             * - If a command buffer was already recording, it must be reset
             * (manually or via
             * VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT).
             * - Every begin() call must follow-up with an end() call
             * afterwards.
             * - If using p_inherit_info, the command buffer must be created
             * with the 'secondary' level flag.
             *
             *
             * [ CPU Command ]                  [Record Stream]
             * +----------------------+         +------------------------+
             * |   .begin() <- start  |         |  [Header: Usage Flags] |
             * |   [Draw Triangle]    | =====>  |  [Op: Bind Pipeline]   |
             * |   [Copy Image]       |         |                        |
             * |   .end()             |         |  [Op: Draw Call]       |
             * |                      |         |  [Footer: End Tag]     |
             * +----------------------+         +------------------------+
             *
             * Example Usage:
             *
             * ```C++
             *
             * vk::command_buffer primary_command(logical_device, ...);
             *
             * primary_command.begin(vk::command_usage::one_time_submit);
             * // perform GPU-specific work
             * primary_command.end();
             *
             * ```
             *
             *
             */
            void begin(
              command_usage p_usage,
              std::span<const command_inherit_info> p_inherit_info = {}) {
                // Resets to zero if get called every frame
                if (m_begin_end_count == 2) {
                    m_begin_end_count = 0;
                }
                m_begin_end_count++;

                std::vector<VkCommandBufferInheritanceInfo> inheritance_infos(
                  p_inherit_info.size());

                for (size_t i = 0; i < inheritance_infos.size(); i++) {
                    inheritance_infos[i] = {
                        .sType =
                          VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO,
                        .renderPass = p_inherit_info[i].renderpass,
                        .subpass = p_inherit_info[i].subpass_index,
                        .framebuffer = p_inherit_info[i].framebuffer
                    };
                }

                VkCommandBufferBeginInfo command_begin_info = {
                    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                    .pNext = nullptr,
                    .flags = static_cast<VkCommandBufferUsageFlags>(p_usage)
                };
                vk_check(
                  vkBeginCommandBuffer(m_command_buffer, &command_begin_info),
                  "vkBeginCommandBuffer");
            }

            /**
             * @brief Stops the recording process, command moves from
             * 'recording' to 'executing' state. Which implies the command is
             * ready to be submitted to the vk::device_queue handle.
             *
             * @brief Additional Considerations:
             * - Cannot end a command buffer if a renderpass is still active.
             * (must invoked renderpass::end beforehand).
             * - If the command_buffer::end returns an error, command handle
             * becomes invalid and cannot be submitted.
             *
             */
            void end() {
                m_begin_end_count++;
                vk_check(vkEndCommandBuffer(m_command_buffer),
                         "vkEndCommandBuffer");
            }

            void set_rendering_input_attachment_indices(
              const rendering_input_attachment_index&
                p_input_attachment_indices) {

                VkRenderingInputAttachmentIndexInfo input_attach_index_info = {
                    .sType =
                      VK_STRUCTURE_TYPE_RENDERING_INPUT_ATTACHMENT_INDEX_INFO_KHR,
                    .colorAttachmentCount =
                      static_cast<uint32_t>(p_input_attachment_indices
                                              .color_attachment_inputs.size()),
                    .pColorAttachmentInputIndices =
                      p_input_attachment_indices.color_attachment_inputs.data(),
                    .pDepthInputAttachmentIndex =
                      &p_input_attachment_indices.depth_attachment_input,
                    .pStencilInputAttachmentIndex =
                      &p_input_attachment_indices.stencil_attachment_input,
                };

                vkCmdSetRenderingInputAttachmentIndices(
                  m_command_buffer, &input_attach_index_info);
            }

            /**
             * @brief Begin recording dynamic rendering pass instance
             *
             * Example Usage:
             * ```C++
             *
             * vk::command_buffer current_command = ...;
             *
             * std::array<vk::rendering_attachment, 1> color_attachments = {
             *      vk::rendering_attachment{
             *          .image_view = ...,
             *          .image_layout = ...,
             *          .resolve_mode = ...,
             *          .resolve_image_layout = ...,
             *          .load = ...,
             *          .store = ...,
             *          .clear_values = {...},
             *      }
             * };
             *
             * std::array<vk::rendering_attachment, 1> depth_attachments = {
             *      vk::rendering_attachment{
             *          .image_view = ...,
             *          .image_layout = ...,
             *          .resolve_mode = ...,
             *          .resolve_image_layout = ...,
             *          .load = ...,
             *          .store = ...,
             *          .clear_values = {...},
             *      }
             * };
             *
             * vk;:rendering_begin_parameters begin_params = {
             *      .render_area = {x, y},
             *      .color_attachments = color_attachments,
             *      .depth_attachments = depth_attachments,
             * };
             * current_command.begin_rendering(begin_params);
             *
             * current_command.end();
             *
             * ```
             *
             */
            void begin_rendering(
              const rendering_begin_parameters& p_parameters) {
                std::vector<VkRenderingAttachmentInfo> color_attachments(
                  p_parameters.color_attachments.size());

                // Loading and setting color attachments (if any are set)
                for (size_t i = 0; i < color_attachments.size(); i++) {
                    rendering_attachment color_attach =
                      p_parameters.color_attachments[i];
                    color_attachments[i] = {
                        .sType =
                          VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO_KHR,
                        .pNext = nullptr,
                        .imageView = color_attach.image_view,
                        .imageLayout =
                          static_cast<VkImageLayout>(color_attach.layout),
                        .resolveMode = static_cast<VkResolveModeFlagBits>(
                          color_attach.resolve_mode),
                        .resolveImageView = color_attach.resolve_image_view,
                        .resolveImageLayout = static_cast<VkImageLayout>(
                          color_attach.resolve_image_layout),
                        .loadOp =
                          static_cast<VkAttachmentLoadOp>(color_attach.load),
                        .storeOp =
                          static_cast<VkAttachmentStoreOp>(color_attach.store),
                        .clearValue = color_attach.clear_values,
                    };
                }

                // Set the depth attachment if the image for it has been set
                VkRenderingAttachmentInfo depth_attachment = {};
                VkRenderingAttachmentInfo stencil_attachment = {};

                if (p_parameters.depth_attachment.image_view != nullptr) {
                    rendering_attachment depth_attach =
                      p_parameters.depth_attachment;

                    depth_attachment = {
                        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                        .pNext = nullptr,
                        .imageView = depth_attach.image_view,
                        .imageLayout =
                          static_cast<VkImageLayout>(depth_attach.layout),
                        .resolveMode = static_cast<VkResolveModeFlagBits>(
                          depth_attach.resolve_mode),
                        .resolveImageView = depth_attach.resolve_image_view,
                        .resolveImageLayout = static_cast<VkImageLayout>(
                          depth_attach.resolve_image_layout),
                        .loadOp =
                          static_cast<VkAttachmentLoadOp>(depth_attach.load),
                        .storeOp =
                          static_cast<VkAttachmentStoreOp>(depth_attach.store),
                        .clearValue = depth_attach.depth_values,
                    };
                }

                // Set the stencil attachment if any has been set
                if (p_parameters.stencil_attachment.image_view != nullptr) {
                    rendering_attachment stencil_attach =
                      p_parameters.stencil_attachment;

                    stencil_attachment = {
                        .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                        .pNext = nullptr,
                        .imageView = stencil_attach.image_view,
                        .imageLayout =
                          static_cast<VkImageLayout>(stencil_attach.layout),
                        .resolveMode = static_cast<VkResolveModeFlagBits>(
                          stencil_attach.resolve_mode),
                        .resolveImageView = stencil_attach.resolve_image_view,
                        .resolveImageLayout = static_cast<VkImageLayout>(
                          stencil_attach.resolve_image_layout),
                        .loadOp =
                          static_cast<VkAttachmentLoadOp>(stencil_attach.load),
                        .storeOp = static_cast<VkAttachmentStoreOp>(
                          stencil_attach.store),
                        .clearValue = stencil_attach.depth_values,
                    };
                }

                VkRenderingInfo rendering_begin_info = {
                    .sType = VK_STRUCTURE_TYPE_RENDERING_INFO_KHR,
                    .pNext = nullptr,
                    .flags = static_cast<VkRenderingFlags>(
                      p_parameters.rendering_flags),
                    .renderArea = p_parameters.render_area,
                    .layerCount = p_parameters.layer_count,
                    .viewMask = p_parameters.view_mask,
                    .colorAttachmentCount =
                      static_cast<uint32_t>(color_attachments.size()),
                    .pColorAttachments = color_attachments.empty()
                                           ? nullptr
                                           : color_attachments.data(),
                    .pDepthAttachment = &depth_attachment,
                    .pStencilAttachment = &stencil_attachment,
                };
                vkCmdBeginRendering(m_command_buffer, &rendering_begin_info);
            }

            /**
             * @brief End recording for dynamic rendering pass
             */
            void end_rendering() { vkCmdEndRendering(m_command_buffer); }

            /**
             * @brief Transferring the raw geomtric data of vertices to the
             * vertex input stage of the graphics pipeline.
             *
             * This implies when starting to draw, to look at specific buffers
             * to find the vertex attributes (position, normals, and color for
             * each vertex)
             *
             * Unlike descriptor sets, vertex buffers are high-frequent data
             * reads automatically by the hardware input's assembler for every
             * vertex being processed.
             *
             * @param p_buffers an arbitrary span of buffers containg vertex
             * attribute data.
             * @param p_first_binding is the index of the first vertex binding
             * to update (usually 0).
             * @param p_offsets is a span of byte offsets specifying where the
             * actual data begins inside each buffer.
             *
             * @brief Additional Consideration:
             * - Number of buffers and their order MUST match what is specified
             * with using `VkVertexInputBindingDescription` or
             * `vk::vertex_attribute` specifications.
             * - Size of `p_buffers` and `p_offsets` must be identical . Where
             * each buffer needs a starting offset.
             * - Every buffer MUST need to be created using
             * `VK_BUFFER_USAGE_VERTEX_BUFFER_BIT`.
             * - Data in these transfers
             *
             *
             * Example Usage:
             *
             * ```C++
             *
             * vk::command_buffer current = ...;
             *
             * std::array<VkBuffer, 1> vertex = { vbo };
             * uint64_t offset = 0;
             * current.bind_vertex_buffers(vertex, std::span<uint64_t>(&offset,
             * 1));
             * ```
             *
             */
            void bind_vertex_buffers(std::span<const VkBuffer> p_buffers,
                                     std::span<const uint64_t> p_offsets = {},
                                     const uint32_t p_first_binding = 0) {
                vkCmdBindVertexBuffers(m_command_buffer,
                                       p_first_binding,
                                       static_cast<uint32_t>(p_buffers.size()),
                                       p_buffers.data(),
                                       p_offsets.data());
            }

            /**
             * @brief Command tells the GPU what amount of bytes are stored in
             * the indices for rendering.
             *
             * @param p_index_buffer is the handle containing the array of
             * indices
             * @param p_offset is the byte starting point (usually 0 unless you
             * store multiple meshes in one buffer).
             *
             * @brief Additional Consideration:
             * - Chosen API (8-bit, 16-bit, 32-bit) must match the bit-width of
             * your data. If you bind a 32-bit buffer as 16-bit, the GPU will
             * read twice as many indices, but each will be complete bad data.
             * - .p_offset: must be aligned to size of the index type (e.g.
             * p_offset % 4 == 0 for uint32).
             *
             * [ Index Buffer (memory) ]            [ GPU Input Assembly ]
             * +-----------------------+            +--------------------+
             * | [0] [1] [2]           | --Bind-->  | Indices Sequencer, |
             * | [2] [3] [0]           |            | State              |
             * +-----------------------+            +--------------------+
             * (Indices 0, 1, 2, ... 5)              (Select Vertices Order)
             *
             */

            /**
             * @brief Used 1 byte per index.
             *
             * Minimal memory, limited to 256 vertices.
             *
             * Example Usage:
             * ```C++
             *
             * vk::command_buffer current = ...;
             *
             * vk::index_buffer8 ibo = ...;
             * current.bind_index_buffer8(ibo);
             * ```
             *
             */
            void bind_index_buffers8(
              const VkBuffer& p_index_buffer,
              const uint64_t p_offset =
                0) /* NOLINT(readability-make-member-function-static) */ {
                vkCmdBindIndexBuffer(m_command_buffer,
                                     p_index_buffer,
                                     p_offset,
                                     VK_INDEX_TYPE_UINT8);
            }

            /**
             * @brief Use 2 bytes per index.
             *
             * Can be used for most 3D models up to 65k verties.
             *
             * ```C++
             *
             * vk::command_buffer current = ...;
             *
             * vk::index_buffer16 ibo = ...;
             * current.bind_index_buffer16(ibo);
             * ```
             *
             */
            void bind_index_buffers16(const VkBuffer& p_index_buffer,
                                      const uint64_t p_offset = 0) {
                vkCmdBindIndexBuffer(m_command_buffer,
                                     p_index_buffer,
                                     p_offset,
                                     VK_INDEX_TYPE_UINT16);
            }

            /**
             * @brief Use 4 bytes per index.
             *
             * Used for more higher-density terrain for complex meshes such as
             * terrain.
             *
             * ```C++
             *
             * vk::command_buffer current = ...;
             *
             * vk::index_buffer32 ibo = ...;
             * current.bind_index_buffer32(ibo);
             * ```
             *
             */
            void bind_index_buffers32(const VkBuffer& p_index_buffer,
                                      const uint64_t p_offset = 0) {
                vkCmdBindIndexBuffer(m_command_buffer,
                                     p_index_buffer,
                                     p_offset,
                                     VK_INDEX_TYPE_UINT32);
            }

            /**
             * @brief Bind the current data that stored in memory to the
             * active descriptor set for execution.
             *
             * This function records instructions into the command buffer to
             * "map" that data into the GPU's register file.
             *
             * Specifically any addresses within the shader that have variables
             * assigned to set = N.
             *
             * @param p_current is the active command recording to perform draw
             * calls.
             * @param p_pipeline_layout is the layout describing descriptor set
             * resources are mapped to.
             *
             * @brief Additional Considerations:
             * - `p_pipeline_layout` MUST be the same layout used to create the
             * currently bound pipeline.
             * - `VkDescriptorSetLayout` used to create the descriptors MUST be
             * included in the graphics pipeline layout configuration.
             * - `m_slot` must match the `set = N` declaration in your shader
             * code.
             * - The descriptor set must have been created with a layout that is
             * "compatible" with the pipeline layout.
             * - This must be invoke within a command buffer recording via
             * `.begin()`.
             *
             * [ Descriptor Set (Data) ]           [ Pipleine Layout ]
             * +-------------------+              +-----------------------+
             * | [Uniform Buffer ]  |             | Slot 0: [ Attached ]  |
             * | [Image Sampler ]   | -> Bind --> | Slot 1: [Empty]       |
             * +-------------------+              +-----------------------+
             *
             */
            void bind_descriptors(
              const VkPipelineLayout& p_pipeline_layout,
              uint64_t p_pipeline_bind_point,
              std::span<const VkDescriptorSet> p_descriptors,
              std::span<const uint32_t> p_dynamic_offsets = {},
              const uint32_t p_starting_slot = 0) {
                vkCmdBindDescriptorSets(
                  m_command_buffer,
                  static_cast<VkPipelineBindPoint>(p_pipeline_bind_point),
                  p_pipeline_layout,
                  p_starting_slot,
                  static_cast<uint32_t>(p_descriptors.size()),
                  p_descriptors.data(),
                  static_cast<uint32_t>(p_dynamic_offsets.size()),
                  p_dynamic_offsets.data());
            }

            /**
             * @brief Attaches the resource descriptor heap to the current
             * command buffer.
             *
             * @param p_heap_info is the heap address range and optional reserve
             * parameters for the tail/region used internally by the driver.
             *
             */
            void bind_resource_heap(const ext::heap_info& p_heap_info) {
                auto vkCmdBindResourceHeapEXT =
                  reinterpret_cast<PFN_vkCmdBindResourceHeapEXT>(
                    vkGetDeviceProcAddr(m_device, "vkCmdBindResourceHeapEXT"));

                if (!vkCmdBindResourceHeapEXT) {
                    return;
                }

                VkBindHeapInfoEXT bind_resource = {
                    .sType = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT,
                    .heapRange = {
                        .address = p_heap_info.heap_range.address,
                        .size = p_heap_info.heap_range.size,
                    },
                    .reservedRangeOffset = p_heap_info.reserve_range_offset,
                    .reservedRangeSize = p_heap_info.reserve_range_size,
                };

                vkCmdBindResourceHeapEXT(m_command_buffer, &bind_resource);
            }

            /**
             * @brief Attaches sampler descriptors heap to the current command
             * buffer.
             *
             * @param p_heap_info is the samplers and reserved parameters.
             *
             */
            void bind_sampler_heap(const ext::heap_info& p_heap_info) {
                auto vkCmdBindSamplerHeapEXT =
                  reinterpret_cast<PFN_vkCmdBindSamplerHeapEXT>(
                    vkGetDeviceProcAddr(m_device, "vkCmdBindSamplerHeapEXT"));

                if (!vkCmdBindSamplerHeapEXT) {
                    return;
                }

                VkBindHeapInfoEXT bind_sampler = {
                    .sType = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT,
                    .heapRange = {
                        .address = p_heap_info.heap_range.address,
                        .size = p_heap_info.heap_range.size,
                    },
                    .reservedRangeOffset = p_heap_info.reserve_range_offset,
                    .reservedRangeSize = p_heap_info.reserve_range_size,
                };

                vkCmdBindSamplerHeapEXT(m_command_buffer, &bind_sampler);
            }

            /**
             * @brief Dispatch compute work items.
             *
             * @param p_group is the number of work groups to dispatch.
             *
             * @brief Additional Considerations:
             * - p_group must be within the limits of the device.
             *
             * Example Usage:
             * ```C++
             * vk::command_buffer current_command = ...;
             * vk::group_count group = {1, 1, 1}; // Dispatching 1 work group in
             * each dimension current_command.dispatch(group);
             * ```
             */
            void dispatch(const group_count& p_group) {
                vkCmdDispatch(
                  m_command_buffer, p_group.x, p_group.y, p_group.z);
            }

            /**
             * @brief Dispatch compute work items indirectly.
             *
             * @param p_buffer is the buffer containing the dispatch parameters.
             * @param p_offset is the offset into the buffer.
             *
             * @brief Additional Considerations:
             * - p_buffer must have been created with
             * VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT.
             * - p_offset must be aligned to 4 bytes.
             *
             * Example Usage:
             * ```C++
             * vk::command_buffer current_command = ...;
             * // Buffer containing dispatch parameters
             * vk::buffer dispatch_params_buffer = ...;
             * current_command.dispatch_indirect(dispatch_params_buffer, 0);
             * ```
             */
            void dispatch_indirect(const VkBuffer& p_buffer,
                                   uint64_t p_offset = 0) {
                vkCmdDispatchIndirect(m_command_buffer, p_buffer, p_offset);
            }

            /**
             * @brief Dispatch compute work items with a base.
             *
             * @param p_base is the base work group to dispatch.
             * @param p_group is the number of work groups to dispatch.
             *
             * @brief Additional Considerations:
             * - p_base and p_group must be within the limits of the device.
             * - p_base and p_group must be within the limits of the device.
             *
             * Example Usage:
             * ```C++
             * vk::command_buffer current_command = ...;
             * vk::group_count base = {0, 0, 0}; // Starting at the first work
             * group vk::group_count group = {1, 1, 1}; // Dispatching 1 work
             * group in each dimension current_command.dispatch_base(base,
             * group);
             * ```
             */
            void dispatch_base(
              const group_count& p_base,
              const group_count&
                p_group) /* NOLINT(bugprone-easily-swappable-parameters) */ {
                vkCmdDispatchBase(m_command_buffer,
                                  p_base.x,
                                  p_base.y,
                                  p_base.z,
                                  p_group.x,
                                  p_group.y,
                                  p_group.z);
            }

            /**
             *
             * @brief Records a non-indexed direct draw into into the command
             * buffer.
             *
             * Executes a non-indexed draw-call directly from a CPU-specified
             * geometry count.
             *
             * Owns issuing standalone vertex-driven draw when vertices are
             * already generated without an index table.
             *
             * @param p_params are the draw configuration that defines the
             * vertex colume, instance count, and starting offset for this draw
             * operation.
             *
             * ```C++
             *
             * primary_command.begin(...);
             *
             * primary_command.draw({
             *      .vertex_count = 3,
             *      .instance_count = 1,
             *      .first_vertex = 0,
             *      .first_instance = 0,
             * });
             *
             * primary_command.end();
             *
             * ```
             *
             */
            void draw(const draw_params& p_params) {
                vkCmdDraw(m_command_buffer,
                          p_params.vertex_count,
                          p_params.instance_count,
                          p_params.first_vertex,
                          p_params.first_instance);
            }

            /**
             *
             * @brief Executes an indexed draw call using a CU-specified slice
             * and given instance bounds.
             *
             * Owns the rendering shared-vertex mesh where topology is
             * configured by a bound index buffer and shifts the base vertex
             * offset.
             *
             * @param p_params are the draw indexed configuration that defines
             * index count, instance count, start of the index, vertex bias, and
             * the instance base.
             *
             * Example Usage:
             *
             * ```C++
             *
             * primary_command.begin(...);
             *
             * primary_command.draw_indexed({
             *      .index_count = 36,
             *      .instance_count = 1,
             *      .first_index = 0,
             *      .vertex_offset = 0,
             *      .first_instance = 0,
             * });
             *
             * primary_command.end();
             *
             * ```
             *
             */
            void draw_indexed(const draw_indexed_params& p_params) {
                vkCmdDrawIndexed(m_command_buffer,
                                 p_params.index_count,
                                 p_params.instance_count,
                                 p_params.first_index,
                                 p_params.vertex_offset,
                                 p_params.first_instance);
            }

            /**
             *
             * @brief Dispatches a non-indexed draw call which the arguments are
             * configured while on the GPU.
             *
             * Shifts draw parameter ownership from the Cu so compute or upload
             * stages can assemble batches via `VkBuffer` while the CPU only
             * fixes the batch count.
             *
             * @param p_buffer is the handle of the buffer holding GPU processed
             * indirect draw records.
             * @param p_offset is the byte offset where the active draw call
             * begins in the `Vkbuffer`.
             * @param p_draw_count is the number of draws that is consumed by
             * this specific offset of the draw within that batch.
             * @param p_stride is the byte spacing between the consecutive draw
             * calls.
             *
             * [GPU Buffer: p_buffer]                 [Draw Execution]
             * +------------------------------+       +----------------------+
             * | [Indirect Record #0]         | ===>  | Consume p_draw_count |
             * | [Indirect Record #1]         |       | non-indexed draws    |
             * +------------------------------+       +----------------------+
             *
             * Example Usage:
             *
             * ```C++
             *
             * primary_command.begin(...);
             *
             * primary_command.draw_indirect(indirect_buffer, 0, draw_count,
             * sizeof(VkDrawIndirectCommand));
             *
             * primary_command.end();
             *
             * ```
             *
             */
            void draw_indirect(const VkBuffer& p_buffer,
                               uint64_t p_offset,
                               uint32_t p_draw_count,
                               uint32_t p_stride) {
                vkCmdDrawIndirect(
                  m_command_buffer, p_buffer, p_offset, p_draw_count, p_stride);
            }

            void draw_indexed_indirect(const VkBuffer& p_buffer,
                                       uint64_t p_offset,
                                       uint32_t p_draw_count,
                                       uint32_t p_stride) {
                vkCmdDrawIndexedIndirect(
                  m_command_buffer, p_buffer, p_offset, p_draw_count, p_stride);
            }

            void draw_indirect_count(const VkBuffer& p_buffer,
                                     uint64_t p_offset,
                                     const VkBuffer& p_count_buffer,
                                     uint64_t p_count_buffer_offset,
                                     uint32_t p_max_draw,
                                     uint32_t p_stride) {
                vkCmdDrawIndirectCount(m_command_buffer,
                                       p_buffer,
                                       p_offset,
                                       p_count_buffer,
                                       p_count_buffer_offset,
                                       p_max_draw,
                                       p_stride);
            }

            void draw_indexed_indirect_count(const VkBuffer& p_buffer,
                                             uint64_t p_offset,
                                             const VkBuffer& p_count_buffer,
                                             uint64_t p_count_buffer_offset,
                                             uint32_t p_max_draw,
                                             uint32_t p_stride) {
                vkCmdDrawIndexedIndirectCount(m_command_buffer,
                                              p_buffer,
                                              p_offset,
                                              p_count_buffer,
                                              p_count_buffer_offset,
                                              p_max_draw,
                                              p_stride);
            }

            /**
             * @brief Performs high-speed raw memory transfers between two
             * buffer handles.
             *
             * Commonly used for uploading data by copying
             * between CPU-visible staging buffers to GPU-local buffers. (faster
             * for GPU to read)
             *
             * @param p_src is the handle to source buffer (incoming data)
             * @param p_dst is the handle to destination buffer (data
             * transfering to)
             * @param p_size_bytes are the total amount of memory to copy in
             * bytes.
             *
             * @brief Additional Considerations:
             * - p_src must have vk::buffer_usage::transfer_src_bit set
             * - p_dst must have vk::buffer_usage::transfer_dst_bit set.
             * - p_size_bytes must be less or equals to size of both source and
             * destination buffers.
             * - Must be called between '.begin()' and '.end()' of a command
             * buffer.
             * - If when you plan to using p_dst after performing this
             * operation, you need to make sure to perform a buffer memory
             * barrier to ensure the copy is finished beforehand.
             *
             * [CPU-Visible Staging (buffer)]        [Dst: GPU-local Buffer]
             * +-------------------------+         +------------------------+
             * | [Data Segment]          |         |    [Identical Copy]    |
             * | [Size: size_bytes]      | =====>  |    [Size: size_bytes]  |
             * |                         |         |                        |
             * +-------------------------+         +------------------------+
             *
             * Example Usage:
             *
             * ```C++
             * vk::buffer staging_buffer(logical_device, ...);
             * vk::buffer vertex_buffer(logical_device, ...);
             *
             * vk::command_buffer primary_command(logical_device, ...);
             *
             * primary_command.begin(vk::command_usage::one_time_submit);
             *
             * // Transferring data from staging to GPU-accessible buffer handle
             * const auto size_bytes = vertices.size_bytes();
             * primary_command.copy(staging_buffer, vertex_buffer, size_bytes)
             *
             * primary_command.end();
             * ```
             *
             */
            void copy_buffer(
              const VkBuffer& p_src,
              const VkBuffer& p_dst,
              uint64_t
                p_size_bytes) /* NOLINT(bugprone-easily-swappable-parameters)
                               */
            {
                VkBufferCopy copy_region{};
                copy_region.size = p_size_bytes;
                vkCmdCopyBuffer(
                  m_command_buffer, p_src, p_dst, 1, &copy_region);
            }

            [[nodiscard]] bool alive() const { return m_command_buffer; }

            /**
             * @brief Primary command buffer calls batch of secondary command
             * buffers.
             *
             * Useful for multithreaded rendering: Recording to different
             * secondary commands with responsibilities of your scenes (UI,
             * Shadow, Geometry, etc).
             *
             * Then being able to link the secondary command buffers to the
             * primary command buffer altogether.
             *
             * @param p_commands are arbitrary secondary command buffers to be
             * executed part of the primary command buffer, if m_command_buffer
             * is a primary command.
             *
             * @brief Additional Considerations:
             * - m_command_buffer must be a primary command buffer.
             * - 'p_commands' MUST be secondary command buffers that have
             * already been closed with the `.end()` API.
             * - Inheritance info used in the secondary `.begin()` MUST match
             * the current state of the primary command buffer.
             *
             *
             * [ PRIMARY COMMAND ]                      [ Secondary Commands ]
             * +--------------------+                   +--------------------+
             * | Begin Command      |                   | [Secondary Cmd A]  |
             * |                    |                   | (Draw UI)          |
             * | Begin RenderPass   | -- [execute] -->  +--------------------+
             * |                    |                   | [Secondary Cmd B] |
             * |    .execute(A, B)  |                   | (Draw Particles)   |
             * +--------------------+                   +--------------------+
             *
             *
             */
            void execute(std::span<const VkCommandBuffer> p_commands) {
                vkCmdExecuteCommands(m_command_buffer,
                                     static_cast<uint32_t>(p_commands.size()),
                                     p_commands.data());
            }

            /**
             *
             * @brief Pushes write descriptors onto a command buffer.
             *
             * Establishes a contract for pushing uniform buffers/image bindings
             * directly into the command buffer with the pipeline layout and
             * descriptor set slot index specified.
             *
             * Rather than mutating reusable descriptor sets in place, which
             * runs the risk of in-flight GPU submission, this operation scopes
             * the intent for updating those bindings into an active recording
             * command buffer and the provided `VkPipelineLayout`.
             *
             *
             * Example Usage:
             *
             * ```C++
             *
             * vk::command_buffer current = ...;
             *
             * std::array<vk::write_image_descriptor> image_descriptors =
             * {....};
             *
             * current.push_descriptor(pipeline.layout(),
             * vk::pipeline_bind_point::graphics, image_descriptors);
             *
             */
            void push_descriptor(
              const pipeline_bind_point& p_bind_point,
              const VkPipelineLayout& p_layout,
              uint32_t p_set,
              std::span<const write_image_descriptor> p_write_image_descriptors,
              std::span<const write_buffer_descriptor>
                p_write_buffer_descriptors = {}) {

                std::vector<VkWriteDescriptorSet> write_descriptors;
                write_descriptors.reserve(p_write_image_descriptors.size() +
                                          p_write_buffer_descriptors.size());

                std::unordered_map<uint32_t,
                                   std::vector<VkDescriptorBufferInfo>>
                  buffer_infos;
                std::unordered_map<uint32_t, std::vector<VkDescriptorImageInfo>>
                  image_infos;

                for (const auto& group : p_write_buffer_descriptors) {
                    for (const auto& uniform : group.uniforms) {
                        buffer_infos[group.dst_binding].emplace_back(
                          uniform.buffer, uniform.offset, uniform.range);
                    }
                    VkWriteDescriptorSet write_descriptor = {
                        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                        .pNext = nullptr,
                        .dstSet = nullptr,
                        .dstBinding = group.dst_binding,
                        .dstArrayElement = group.dst_array_element,
                        .descriptorCount = static_cast<uint32_t>(
                          buffer_infos[group.dst_binding].size()),
                        .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
                        .pBufferInfo = buffer_infos[group.dst_binding].data(),
                    };

                    write_descriptors.emplace_back(write_descriptor);
                }

                for (const auto& group : p_write_image_descriptors) {
                    for (const auto& sample_image : group.sample_images) {
                        image_infos[group.dst_binding].emplace_back(
                          sample_image.sampler,
                          sample_image.view,
                          static_cast<VkImageLayout>(sample_image.layout));
                    }

                    VkWriteDescriptorSet write_descriptor = {
                        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                        .pNext = nullptr,
                        .dstSet = nullptr,
                        .dstBinding = group.dst_binding,
                        .dstArrayElement = group.dst_array_element,
                        .descriptorCount = static_cast<uint32_t>(
                          image_infos[group.dst_binding].size()),
                        .descriptorType =
                          VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
                        .pImageInfo = image_infos[group.dst_binding].data(),
                    };

                    write_descriptors.emplace_back(write_descriptor);
                }

                vkCmdPushDescriptorSet(
                  m_command_buffer,
                  static_cast<VkPipelineBindPoint>(p_bind_point),
                  p_layout,
                  p_set,
                  static_cast<uint32_t>(write_descriptors.size()),
                  write_descriptors.data());
            }

            /**
             * @brief Sends small and constantly updated streams of data
             * directly into the command buffer for shaders to read.
             *
             * @tparam T is the type of the data whose raw bytes are captured
             * during the command recording.
             * @param p_data is the small data the shaders will read for the
             * upcoming draw/dispatch.
             * @param p_offset is the offset inside of the push_data region
             * where this data may start at.
             */
            template<typename T>
            void push_data(const T& p_data, uint32_t p_offset = 0) {
                if (!vkCmdPushDataEXT) {
                    return;
                }

                VkPushDataInfoEXT push_data_info = {
                    .sType = VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT,
                    .pNext = nullptr,
                    .offset = p_offset,
                    .data = {
                        .address = &p_data,
                        .size = sizeof(p_data),
                    },
                };

                vkCmdPushDataEXT(m_command_buffer, &push_data_info);
            }

            /**
             * @brief performs vkCmdPipelineBarrier to handle transitioning
             * image layouts
             *
             * @param p_command is the current command buffer to record the
             * image layout transition
             * @param p_format is the image format to make sure if there is a
             * depth format available then request the aspect mask to include
             * the stencil bit
             * @param p_old is the source image layout transition from
             * @param p_new is the destination image layout transition to.
             *
             *
             * ```C++
             *
             * sample_image texture_image(logical_device, ...);
             *
             *
             * texture_image.pipeline_barriers(temp_command, some_vk_format,
             * VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
             *
             * // do some operation during this transition image layout
             * // such as copying from an buffer data to an image
             * // staging_buffer.copy_to_image(...);
             *
             * texture_image.pipeline_barriers(temp_command, some_vk_format,
             * VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
             * VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
             *
             * ```
             *
             */
            void pipeline_barriers(
              const VkImage& p_image,
              VkFormat p_format,
              VkImageLayout p_old,
              VkImageLayout p_new,
              uint32_t p_aspect_mask = VK_IMAGE_ASPECT_COLOR_BIT,
              uint32_t p_layer_count = 1) {

                VkImageMemoryBarrier image_memory_barrier = {
                    .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
                    .pNext = nullptr,
                    .srcAccessMask = 0,
                    .dstAccessMask = 0,
                    .oldLayout = p_old,
                    .newLayout = p_new,
                    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                    .image = p_image,
                    .subresourceRange = {
                        .aspectMask = static_cast<VkImageAspectFlags>(p_aspect_mask),
                        .baseMipLevel = 0,
                        .levelCount = 1,
                        .baseArrayLayer = 0,
                        .layerCount = p_layer_count,
                    },
                };

                VkPipelineStageFlags source_stage = VK_PIPELINE_STAGE_NONE;
                VkPipelineStageFlags dst_stages = VK_PIPELINE_STAGE_NONE;

                if (p_new == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL ||
                    has_stencil_attachment(p_format)) {

                    image_memory_barrier.subresourceRange.aspectMask =
                      VK_IMAGE_ASPECT_DEPTH_BIT;

                    // Assuming has_stencil_attachment(p_format) is defined
                    // elsewhere works as the same as the if-statement, leaving
                    // it here for testing purposes
                    // image_memory_barrier.subresourceRange.aspectMask |=
                    // has_stencil_attachment(p_format) ?
                    // VK_IMAGE_ASPECT_STENCIL_BIT : VK_IMAGE_ASPECT_DEPTH_BIT;
                    if (has_stencil_attachment(p_format)) {
                        image_memory_barrier.subresourceRange.aspectMask |=
                          VK_IMAGE_ASPECT_STENCIL_BIT;
                    }
                }
                else {
                    image_memory_barrier.subresourceRange.aspectMask =
                      VK_IMAGE_ASPECT_COLOR_BIT;
                }

                // 3. Main Transition Logic using Combined Switch
                const uint64_t current_layout =
                  encode_imag_layout(p_old, p_new);

                switch (current_layout) {

                    // UNDEFINED -> SHADER_READ_ONLY_OPTIMAL
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL): {
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // UNDEFINED -> GENERAL
                    case encode_imag_layout(VK_IMAGE_LAYOUT_UNDEFINED,
                                            VK_IMAGE_LAYOUT_GENERAL): {
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // UNDEFINED -> TRANSFER_DST_OPTIMAL
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL): {
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_TRANSFER_WRITE_BIT;
                        source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
                        dst_stages = VK_PIPELINE_STAGE_TRANSFER_BIT;
                        break;
                    }

                    // SHADER_READ_ONLY_OPTIMAL -> TRANSFER_DST_OPTIMAL (Convert
                    // back from read-only to transferr)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_TRANSFER_WRITE_BIT;
                        source_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        dst_stages = VK_PIPELINE_STAGE_TRANSFER_BIT;
                        break;
                    }

                    // TRANSFER_DST_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL (Convert
                    // from updateable texture to shader read-only)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_TRANSFER_WRITE_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // UNDEFINED -> DEPTH_STENCIL_ATTACHMENT_OPTIMAL (Convert
                    // depth texture from undefined state)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL): {
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                          VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
                        source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
                        dst_stages = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
                        break;
                    }

                    // SHADER_READ_ONLY_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL
                    // (Wait for render pass to complete - Note: This case is
                    // unusual but kept as per your original logic)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL): {
                        // Note: Your original code had conflicting
                        // re-assignments for source_stage/dst_stages here. The
                        // last pair of assignments is used.
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask = 0;
                        source_stage =
                          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // SHADER_READ_ONLY_OPTIMAL -> COLOR_ATTACHMENT_OPTIMAL
                    // (Convert back from read-only to color attachment)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
                        source_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        dst_stages =
                          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                        break;
                    }

                    // COLOR_ATTACHMENT_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL
                    // (Convert from updateable color to shader read-only)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        source_stage =
                          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // SHADER_READ_ONLY_OPTIMAL ->
                    // DEPTH_STENCIL_ATTACHMENT_OPTIMAL (Convert back from
                    // read-only to depth attachment)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                      VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
                        source_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        dst_stages = VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
                        break;
                    }

                    // DEPTH_STENCIL_ATTACHMENT_OPTIMAL ->
                    // SHADER_READ_ONLY_OPTIMAL (Convert from updateable depth
                    // texture to shader read-only)
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                      VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_SHADER_READ_BIT;
                        source_stage =
                          VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
                        dst_stages = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                        break;
                    }

                    // LAYOUT_UNDEFINED -> COLOR_ATTACHMENT_OPTIMAL
                    // Transition to a color attachment
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL): {
                        image_memory_barrier.srcAccessMask = 0;
                        image_memory_barrier.dstAccessMask =
                          VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

                        source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
                        dst_stages =
                          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                        break;
                    }

                    // COLOR_ATTACHMENT_OPTIMAL -> PRESENT_SRC_KHR
                    // Transition from being a color attachment to being a
                    // presentable operation
                    case encode_imag_layout(
                      VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                      VK_IMAGE_LAYOUT_PRESENT_SRC_KHR): {
                        image_memory_barrier.srcAccessMask =
                          VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
                        image_memory_barrier.dstAccessMask = 0;

                        source_stage =
                          VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
                        dst_stages = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
                        break;
                    }

                    default: {
                        // Unhandled Transition
                        break;
                    }
                }

                vkCmdPipelineBarrier(m_command_buffer,
                                     source_stage,
                                     dst_stages,
                                     0, // dependencyFlags
                                     0,
                                     nullptr,
                                     0,
                                     nullptr,
                                     1,
                                     &image_memory_barrier);
            }

            /**
             * @brief Records one or more image memory barriers targeting an
             * image.
             *
             * Tells the driver to synchronize an `VkImage` across pipeline
             * stages, memory accesses, image layouts, and queue families. The
             * driver turns those barriers into cache flushes, invalidations,
             * and metadata updates (DCC, HiZ, or FMask).
             *
             * This allows the driver to order prior work before later work gets
             * executed, control cache availability on an image, including the
             * transition layout when needed.
             *
             * This call sends the `VkDependencyInfo` with the `dependencyFlags`
             * set to zero.
             *
             * @brief Additional Considerations
             *
             * +------------------+----------------------------+---------------+
             * oldLayout          |   barrier (image)         |      newLayout |
             * +---------------------------------------------------------------+
             * UNDEFINED          ─> drop meta / fast-clear ─> ATTACH/GENERAL
             * COLOR_ATTACHMENT   ─> flush + compress  ─> SHADER_READ_ONLY
             * SHADER_READ_ONLY   ─> invalidate / keep ─> TRANSFER_SRC/GENERAL
             * DEPTH_ATTACHMENT   ─> HiZe / flush  ─> DEPTH_READ_ONLY/GENERAL
             * +---------------------------------------------------------------+
             *
             * @brief Compression/Layout Transitions:
             * - UNDEFINED drops old data so drivers can discard processing
             * them.
             * - Cross-engine hops can force decompression/resolves when target
             * unit lack compression support.
             * - Depth/stencil transitions may refresh HiZ /depth data; aspect
             * masks must match the image (e.g. depth_bit, stencil_bit)
             * - old_layout must match the tracked state (or UNDEFINED);
             * HOST_BIT only allows for host-valid layouts (e.g. preinitialized)
             *
             */
            void pipeline_barriers(
              std::span<const v2::image_memory_barrier> p_barriers,
              dependency_flags p_dependency_flags = dependency_flags::none) {
                std::vector<VkImageMemoryBarrier2> barriers;
                barriers.reserve(p_barriers.size());
                for (const auto& barrier : p_barriers) {
                    VkImageMemoryBarrier2 image_memory_barrier = {
                        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                        .pNext = nullptr,
                        .srcStageMask = static_cast<VkPipelineStageFlags>(barrier.src_stage_mask),
                        .srcAccessMask = static_cast<VkAccessFlags>(barrier.src_access_mask),
                        .dstStageMask = static_cast<VkPipelineStageFlags>(barrier.dst_stage_mask),
                        .dstAccessMask = static_cast<VkAccessFlags>(barrier.dst_access_mask),
                        .oldLayout = static_cast<VkImageLayout>(barrier.old_layout),
                        .newLayout = static_cast<VkImageLayout>(barrier.new_layout),
                        .srcQueueFamilyIndex = barrier.src_queue_family_index,
                        .dstQueueFamilyIndex = barrier.dst_queue_family_index,
                        .image = barrier.image,
                        .subresourceRange = {
                            .aspectMask = static_cast<VkImageAspectFlags>(barrier.subresource_range.aspect_mask),
                            .baseMipLevel = barrier.subresource_range.base_mip_level,
                            .levelCount = barrier.subresource_range.level_count,
                            .baseArrayLayer = barrier.subresource_range.base_array_layer,
                            .layerCount = barrier.subresource_range.layer_count,
                        },
                    };

                    barriers.emplace_back(image_memory_barrier);
                }

                VkDependencyInfo dependency_info = {
                    .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                    .pNext = nullptr,
                    .dependencyFlags =
                      static_cast<VkDependencyFlags>(p_dependency_flags),
                    .memoryBarrierCount = 0,
                    .pMemoryBarriers = nullptr,
                    .bufferMemoryBarrierCount = 0,
                    .pBufferMemoryBarriers = nullptr,
                    .imageMemoryBarrierCount =
                      static_cast<uint32_t>(barriers.size()),
                    .pImageMemoryBarriers = barriers.data(),
                };
                vkCmdPipelineBarrier2(m_command_buffer, &dependency_info);
            }

            /**
             *  @brief Records multiple buffer memory barriers on particular
             * `VkBuffer`'s.
             *
             * Tells the GPU to finish earler work on a buffer before later work
             * reads or writes to it, keeping caches in sync. Buffers has no
             * image layouts or compression involved.
             *
             * Sets the `dependencyFlags` to zero and no global or image
             * barriers.
             *
             * +----------------+---------------------+----------------------+
             * range            |   barrier (buffer)  |         scope        |
             * +-------------------------------------------------------------+
             * offset .. +size |   flush/inval/wait   | stage (src -> dst)   |
             * VK_WHOLE_SIZE   |   Full Buffer Sync   | Access (src -> dst)  |
             * NO_QFO_TRANSFER |  QUEUE_FAMILY_IGNORE | same-queue only      |
             * +-------------------------------------------------------------+
             *
             * @brief Additional Notes
             * - Queue Ownership: Sets both queue indices (src and dst) to
             * `VK_QUEUE_FAMILY_IGNORED`, meaning the buffer stays on the
             * current queue and no cross-queue ownership is involved.
             * - Range & Alignment: Clamped `offset` and `size`
             * (`VK_WHOLE_SIZE`); out-of-bounds range or invalid `HOST_BIT`
             * access masks trigger validation errors.
             * - Overlap: Barriers do not automatically lock a buffer region, if
             * two barriers touch those same regions. The GPU still needs to
             * know when to wait via stages (src -> dst) and which cache to push
             * out and re-read via accesses (src -> dst).
             *
             */
            void pipeline_barriers(
              std::span<const v2::buffer_memory_barrier> p_memory_barriers,
              dependency_flags p_dependency_flags) {
                std::vector<VkBufferMemoryBarrier2> buffer_memory_barriers;
                buffer_memory_barriers.reserve(p_memory_barriers.size());

                for (const auto& barrier : p_memory_barriers) {
                    VkBufferMemoryBarrier2 memory_barrier = {
                        .sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2,
                        .pNext = nullptr,
                        .srcStageMask =
                          static_cast<VkPipelineStageFlags2>(barrier.src_stage),
                        .srcAccessMask =
                          static_cast<VkAccessFlags2>(barrier.src_access),
                        .dstStageMask =
                          static_cast<VkPipelineStageFlags2>(barrier.dst_stage),
                        .dstAccessMask =
                          static_cast<VkAccessFlags2>(barrier.dst_access),
                        .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                        .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                        .buffer = barrier.buffer,
                        .offset = barrier.offset,
                        .size = barrier.size,
                    };
                    buffer_memory_barriers.emplace_back(memory_barrier);
                }

                VkDependencyInfo dep_info = {
                    .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
                    .pNext = nullptr,
                    .dependencyFlags =
                      static_cast<VkDependencyFlags>(p_dependency_flags),
                    .memoryBarrierCount = 0,
                    .pMemoryBarriers = nullptr,
                    .bufferMemoryBarrierCount =
                      static_cast<uint32_t>(buffer_memory_barriers.size()),
                    .pBufferMemoryBarriers = buffer_memory_barriers.data(),
                    .imageMemoryBarrierCount = 0,
                    .pImageMemoryBarriers = nullptr,
                };

                vkCmdPipelineBarrier2(m_command_buffer, &dep_info);
            }

            /**
             * @brief Copies regions of a source image to a destination image
             *  supporting scaling, filtering, and format conversions.
             *
             * Useful for generating mipmap chains, downscaling/upscaling
             * images, or copying between images with different layouts or
             * dimensions.
             *
             * @param p_images Contains source and destination images along with
             * their layouts.
             * @param p_blits specifies the 3D regions and subresources layers
             * for both of the source and destination images.
             * @param p_filter is the interpolation filter to apply if scalling
             * occurs (e.g. linear or nearest).
             *
             * @brief Additional Considerations:
             * - Source and destination images must be created appropriately
             * with VK_IMAGE_USAGE_TRANSFER_SRC_BIT and
             * VK_IMAGE_USAGE_TRANSFER_DST_BIT respectively.
             * - Regions specified in p_blits must be within the bounds of both
             * the source and destination images.
             * - If scaling is performed, the filter specified in p_filter will
             * determine how pixel values are interpolated.
             * - The command must be recorded between .begin() and .end() of a
             * command buffer.
             * - If the source and destination images have different formats,
             * the Vulkan implementation must support the format conversion for
             * the blit operation to succeed.
             *
             */
            void blit_image(const image_targets& p_images,
                            std::span<const image_blit> p_blits,
                            filter p_filter = filter::linear) {
                std::vector<VkImageBlit> blits(p_blits.size());
                for (uint32_t i = 0; i < p_blits.size(); i++) {
                    blits[i] = {
                        .srcSubresource = {
                            .aspectMask = static_cast<VkImageAspectFlags>(p_blits[i].src.aspect_mask),
                            .mipLevel = p_blits[i].src.mip_level,
                            .baseArrayLayer = p_blits[i].src.base_array_layer,
                            .layerCount = p_blits[i].src.layer_count,
                        },
                        .srcOffsets = {p_blits[i].src_offsets[0], p_blits[i].src_offsets[1]},
                        .dstSubresource = {
                            .aspectMask = static_cast<VkImageAspectFlags>(p_blits[i].dst.aspect_mask),
                            .mipLevel = p_blits[i].dst.mip_level,
                            .baseArrayLayer = p_blits[i].dst.base_array_layer,
                            .layerCount = p_blits[i].dst.layer_count,
                        },
                        .dstOffsets = {p_blits[i].dst_offsets[0], p_blits[i].dst_offsets[1]}
                    };
                }
                vkCmdBlitImage(m_command_buffer,
                               p_images.src.image,
                               static_cast<VkImageLayout>(p_images.src.layout),
                               p_images.dst.image,
                               static_cast<VkImageLayout>(p_images.dst.layout),
                               static_cast<uint32_t>(blits.size()),
                               blits.data(),
                               static_cast<VkFilter>(p_filter));
            }

            /*
             * @brief Sets the viewport for the command buffer
             * @param p_viewport_params The viewport parameters
             * @param p_first_viewport The index of the first viewport to set
             *
             * Example Usage:
             * ```C++
             * vk::command_buffer current = ...;
             * vk::viewport_params viewport = {
             *     .x = 0.0f,
             *     .y = 0.0f,
             *     .width = 800.0f,
             *     .height = 600.0f,
             *     .min_depth = 0.0f,
             *     .max_depth = 1.0f,
             * };
             * current.set_viewport(std::views::single(viewport), 0);
             * ```

             */
            void set_viewport(
              std::span<const viewport_params> p_viewport_params,
              uint32_t p_first_viewport) {
                std::vector<VkViewport> viewports(p_viewport_params.size());

                for (uint32_t i = 0; i < viewports.size(); i++) {
                    const auto viewport = p_viewport_params[i];
                    viewports[i] = {
                        .x = viewport.x,
                        .y = viewport.y,
                        .width = viewport.width,
                        .height = viewport.height,
                        .minDepth = viewport.min_depth,
                        .maxDepth = viewport.max_depth,
                    };
                }
                vkCmdSetViewport(m_command_buffer,
                                 p_first_viewport,
                                 static_cast<uint32_t>(viewports.size()),
                                 viewports.data());
            }

            /**
             * @brief Sets the scissor for the command buffer
             * @param p_scissor_params The scissor parameters
             * @param p_first_scissor The index of the first scissor to set
             */
            void set_scissor(std::span<const scissor_params> p_scissor_params,
                             uint32_t p_first_scissor) {
                std::vector<VkRect2D> scissors(p_scissor_params.size());

                for (uint32_t i = 0; i < scissors.size(); i++) {
                    const auto scissor = p_scissor_params[i];
                    scissors[i] = {
                        .offset = scissor.offset,
                        .extent = scissor.extent,
                    };
                }

                vkCmdSetScissor(m_command_buffer,
                                p_first_scissor,
                                static_cast<uint32_t>(scissors.size()),
                                scissors.data());
            }

            /**
             * @brief Explicitly API to properly do command buffer cleanup
             */
            void destruct() {
                vkFreeCommandBuffers(
                  m_device, m_command_pool, 1, &m_command_buffer);
                vkDestroyCommandPool(m_device, m_command_pool, nullptr);
            }

            operator VkCommandBuffer() const { return m_command_buffer; }

            operator VkCommandBuffer() { return m_command_buffer; }

        private:
            VkDevice m_device = nullptr;
            uint32_t m_begin_end_count = 0;
            VkCommandPool m_command_pool = nullptr;
            VkCommandBuffer m_command_buffer = nullptr;

            PFN_vkCmdPushDataEXT vkCmdPushDataEXT;
        };
    };
};