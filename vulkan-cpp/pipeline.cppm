module;

#include <vulkan/vulkan.h>
#include <span>
#include <vector>
#include <cstdint>
#include <array>
#include <ranges>
#include <algorithm>
#include <optional>

export module vk:pipeline;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {

        struct input_assembly_state {
            primitive_topology topology = primitive_topology::triangle_list;
            bool primitive_restart_enable = false;
        };

        struct viewport_state {
            uint8_t viewport_count = 1;
            uint8_t scissor_count = 1;
        };

        struct rasterization_state {
            bool depth_clamp_enabled = false;
            bool rasterizer_discard_enabled = false;
            polygon_mode polygon_mode = polygon_mode::fill;
            cull_mode cull_mode = cull_mode::none;
            front_face front_face = front_face::counter_clockwise;
            bool depth_bias_enabled = false;
            float depth_bias_constant = 0.f;
            float depth_bias_clamp = 0.f;
            float depth_bias_slope = 0.f;
            float line_width = 1.f;
        };

        struct multisample_state {
            sample_bit rasterization_samples = sample_bit::count_1;
            bool shading_enabled = false;
            float min_shading = 1.f;                 // optional
            std::span<uint32_t> p_sample_masks = {}; // optional
            bool alpha_to_coverage_enable = false;   // optional
            bool alpha_to_one_enable = false;        // optional
        };

        struct color_blend_attachment_state {
            bool blend_enabled = true;
            blend_factor src_color_blend_factor = blend_factor::src_alpha;
            blend_factor dst_color_blend_factor =
              blend_factor::one_minus_src_alpha;
            blend_op color_blend_op = blend_op::add;
            blend_factor src_alpha_blend_factor = blend_factor::one;
            blend_factor dst_alpha_blend_factor = blend_factor::zero;
            blend_op alpha_blend_op = blend_op::add;
            uint32_t color_write_mask =
              color_component::red | color_component::green |
              color_component::blue | color_component::alpha;
        };

        struct color_blend_state {
            bool logic_op_enable = false;
            logical_op logical_op = logical_op::copy;
            std::span<const color_blend_attachment_state> attachments;
            std::span<float> blend_constants;
        };

        struct depth_stencil_state {
            bool depth_test_enable = true;
            bool depth_write_enable = true;
            compare_op depth_compare_op = compare_op::less;
            bool depth_bounds_test_enable = false;
            bool stencil_test_enable = false;
        };

        /**
         * @param renderpass is required for a VkPipeline to know up front
         * @param shader_modules is a std::span<VkShaderModule> of the loaded
         * shader sources for the pipeline to correspond to
         * @param descriptor_layouts are the VkDescriptorSetLayout that you pass
         * up front to the graphics pipeline if there are any provided
         * @param input_assembly is for configuring the state of the input
         * assembly for the graphics pipeline
         * @param viewport_state is for configuring state of the viewport for
         * this graphics pipeline
         * @param rasterization_state is to configure how the topology and
         * rasterization with this graphics pipeline is configured.
         * @param multisample is to configure the graphics pipeline's
         * multisample state
         * @param color_blend is configuring the graphics pipeline state for
         * specifying color blending
         * @param depth_stencil_enable is used to toggle to use this graphics
         * pipeline with an additional of depth stencil or just the color blend.
         * @param depth_stencil is for specifying to this graphics pipeline
         * configuring the depth stencil configurations.
         * @param dynamic_states is specifying the dynamic state of the viewport
         * and scissor to configure for this graphics pipeline
         */
        struct pipeline_params {
            bool use_render_pipeline = false;
            bool enable_descriptor_heaps = false;
            std::span<const vk::format> color_attachment_formats = {};
            const vk::format depth_format;
            const vk::format stencil_format;
            VkRenderPass renderpass = nullptr;
            std::span<const shader_handle> shader_modules{};
            std::span<const VkVertexInputAttributeDescription>
              vertex_attributes;
            std::span<const VkVertexInputBindingDescription>
              vertex_bind_attributes;
            std::span<VkDescriptorSetLayout> descriptor_layouts;

            input_assembly_state input_assembly;
            viewport_state viewport;
            rasterization_state rasterization;
            multisample_state multisample;
            color_blend_state color_blend;
            bool depth_stencil_enabled = false;
            depth_stencil_state depth_stencil;
            std::span<dynamic_state> dynamic_states = {};

            std::span<const push_constant_range> push_constants{};
        };

        /**
         * @brief pipeline represents a vulkan graphics pipeline implementation
         */
        class pipeline {
        public:
            pipeline() = default;

            /**
             * @brief constructs the graphics pipeline handle
             *
             * @param p_device is logical device to create the graphics pipeline
             * handles
             * @param p_params are the parameters for creating the pipelines
             * with
             */
            pipeline(const VkDevice& p_device,
                     const pipeline_params& p_params,
                     std::optional<rendering_input_attachment_index>
                       p_color_attachment_index = std::nullopt)
              : m_device(p_device) {
                configure(p_params, p_color_attachment_index);
            }

            ~pipeline() = default;

            /**
             * @brief explicit API for creating a VkPipeline and
             * VkPipelineLayout handle
             *
             * Code Usage Example
             *
             * ```C++
             *
             * vk::pipeline_params pipeline_params = {
             *      .renderpass = main_renderpass // pass in VkRenderPass handle
             *      .shader_modules = shader_resource.handles() // sets the
             * std::span<const shader_module> .vertex_attributes =
             * shader_resource.vertex_attributes(), .vertex_bind_attributes =
             * shader_resource.vertex_bind_attributes(), .descriptor_layouts =
             * layouts
             * };
             *
             * vk::pipeline graphics_pipeline(logical_device, pipeline_params);
             *
             * // or when need to invalidate, explicitly call create
             * graphics_pipeline.create(pipeline_params);
             *
             * ```
             *
             * @param p_params is the parameters required to set the graphics
             * pipeline handles
             *
             * More info on vulkan's official
             * [docs](https://docs.vulkan.org/refpages/latest/refpages/source/vkCreateGraphicsPipelines.html)
             */
            void configure(const pipeline_params& p_params,
                           std::optional<rendering_input_attachment_index>
                             p_color_attachment_index = std::nullopt) {
                std::vector<VkPipelineShaderStageCreateInfo>
                  pipeline_shader_stages(p_params.shader_modules.size());

                uint32_t shader_src_index = 0;

                // 1. Load in and setup the VKShaderModule handlers for
                // VkPipeline
                for (const shader_handle& src : p_params.shader_modules) {
                    VkShaderStageFlags stage =
                      static_cast<VkShaderStageFlags>(src.stage);
                    pipeline_shader_stages[shader_src_index] =
                      VkPipelineShaderStageCreateInfo{
                          .sType =
                            VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                          .pNext = src.next_ptr,
                          .stage = static_cast<VkShaderStageFlagBits>(stage),
                          .module = src.module,
                          .pName = "main"
                      };

                    shader_src_index++;
                }

                // 2. Setting up the vertex attribute details for VkPipeline
                std::span<const VkVertexInputBindingDescription>
                  bind_attributes = p_params.vertex_bind_attributes;
                std::span<const VkVertexInputAttributeDescription> attributes =
                  p_params.vertex_attributes;

                VkPipelineVertexInputStateCreateInfo vertex_input_info = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
                    .vertexBindingDescriptionCount =
                      static_cast<uint32_t>(bind_attributes.size()),
                    .pVertexBindingDescriptions = bind_attributes.data(),
                    .vertexAttributeDescriptionCount =
                      static_cast<uint32_t>(attributes.size()),
                    .pVertexAttributeDescriptions = attributes.data()
                };

                VkPipelineInputAssemblyStateCreateInfo input_assembly = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
                    .topology = static_cast<VkPrimitiveTopology>(
                      p_params.input_assembly.topology),
                    .primitiveRestartEnable =
                      p_params.input_assembly.primitive_restart_enable,
                };

                VkPipelineViewportStateCreateInfo viewport_state = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
                    .viewportCount = p_params.viewport.viewport_count,
                    .scissorCount = p_params.viewport.scissor_count,
                };

                // if lineWidth is zero, validation layers will occur
                // because cant be zero. Must be set to 1.0f
                VkPipelineRasterizationStateCreateInfo rasterizer_ci = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
                    .depthClampEnable =
                      p_params.rasterization.depth_clamp_enabled,
                    .rasterizerDiscardEnable =
                      p_params.rasterization.rasterizer_discard_enabled,
                    .polygonMode = static_cast<VkPolygonMode>(
                      p_params.rasterization.polygon_mode),
                    .cullMode = static_cast<VkCullModeFlags>(
                      p_params.rasterization.cull_mode),
                    .frontFace = static_cast<VkFrontFace>(
                      p_params.rasterization.front_face),
                    .depthBiasEnable =
                      p_params.rasterization.depth_bias_enabled,
                    .depthBiasConstantFactor =
                      p_params.rasterization.depth_bias_constant,
                    .depthBiasClamp = p_params.rasterization.depth_bias_clamp,
                    .depthBiasSlopeFactor =
                      p_params.rasterization.depth_bias_slope,
                    .lineWidth = p_params.rasterization.line_width
                };

                VkPipelineMultisampleStateCreateInfo multisampling_ci = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
                    .rasterizationSamples = static_cast<VkSampleCountFlagBits>(
                      p_params.multisample.rasterization_samples),
                    .sampleShadingEnable = p_params.multisample.shading_enabled,
                    .minSampleShading = p_params.multisample.min_shading,
                    .pSampleMask = p_params.multisample.p_sample_masks.data(),
                    .alphaToCoverageEnable =
                      p_params.multisample.alpha_to_coverage_enable,
                    .alphaToOneEnable =
                      p_params.multisample.alpha_to_one_enable,
                };

                std::vector<VkPipelineColorBlendAttachmentState>
                  color_blend_attachments(
                    p_params.color_blend.attachments.size());

                for (size_t i = 0; i < color_blend_attachments.size(); i++) {
                    color_blend_attachments[i] = {
                        .blendEnable =
                          p_params.color_blend.attachments[i].blend_enabled,
                        .srcColorBlendFactor = static_cast<VkBlendFactor>(
                          p_params.color_blend.attachments[i]
                            .src_color_blend_factor), // Enabled: alpha blending
                        .dstColorBlendFactor = static_cast<VkBlendFactor>(
                          p_params.color_blend.attachments[i]
                            .dst_color_blend_factor), // Enabled: alpha blending
                        .colorBlendOp = static_cast<VkBlendOp>(
                          p_params.color_blend.attachments[i]
                            .color_blend_op), // Enabled: alpha blending
                        .srcAlphaBlendFactor = static_cast<VkBlendFactor>(
                          p_params.color_blend.attachments[i]
                            .src_alpha_blend_factor), // Enabled: alpha blending
                        .dstAlphaBlendFactor = static_cast<VkBlendFactor>(
                          p_params.color_blend.attachments[i]
                            .dst_alpha_blend_factor), // Enabled: alpha blending
                        .alphaBlendOp = static_cast<VkBlendOp>(
                          p_params.color_blend.attachments[i]
                            .alpha_blend_op), // Enabled: alpha blending
                        .colorWriteMask = static_cast<VkColorComponentFlags>(
                          p_params.color_blend.attachments[i].color_write_mask),
                    };
                }

                VkPipelineColorBlendStateCreateInfo color_blending_ci = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
                    .logicOpEnable = p_params.color_blend.logic_op_enable,
                    .logicOp = static_cast<VkLogicOp>(
                      p_params.color_blend.logical_op), // Optional
                    .attachmentCount =
                      static_cast<uint32_t>(color_blend_attachments.size()),
                    .pAttachments = color_blend_attachments.data(),
                    // these are optional
                    .blendConstants = { 0.f, 0.f, 0.f, 0.f }
                    // optional -- set to default in being 0.0f's
                };

                // Using ranges to load in the floats from an arbitrary array
                // into this. Though it should only be valid to accept only 4
                // floats rather then N arbitrary floats in this buffer.
                if (!p_params.color_blend.blend_constants.empty()) {
                    // Get the first 4 elements in the span as those are
                    // the data we are to set the .blendConstants to.
                    // As .blendConstants only take up to 4 elements in the
                    // array.
                    std::span<float, 4> color_blend_constants =
                      p_params.color_blend.blend_constants.first<4>();
                    std::ranges::copy(color_blend_constants.begin(),
                                      color_blend_constants.end(),
                                      color_blending_ci.blendConstants);
                }

                VkPipelineDepthStencilStateCreateInfo
                  pipeline_deth_stencil_state_ci = {
                      .sType =
                        VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
                      .depthTestEnable =
                        p_params.depth_stencil.depth_test_enable,
                      .depthWriteEnable =
                        p_params.depth_stencil.depth_write_enable,
                      .depthCompareOp = static_cast<VkCompareOp>(
                        p_params.depth_stencil.depth_compare_op),
                      .depthBoundsTestEnable =
                        p_params.depth_stencil.depth_bounds_test_enable,
                      .stencilTestEnable =
                        p_params.depth_stencil.stencil_test_enable,
                  };

                //! @note -- pipeline states needs to be baked into the pipeline
                //! state
                VkPipelineDynamicStateCreateInfo dynamic_state_ci = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
                    .dynamicStateCount =
                      static_cast<uint32_t>(p_params.dynamic_states.size()),
                    .pDynamicStates = reinterpret_cast<const VkDynamicState*>(
                      p_params.dynamic_states.data())
                };

                std::vector<VkPushConstantRange> push_constants(
                  p_params.push_constants.size());

                for (uint32_t i = 0; i < push_constants.size(); i++) {
                    const push_constant_range data = p_params.push_constants[i];
                    push_constants[i] = {
                        .stageFlags =
                          static_cast<VkShaderStageFlags>(data.stage),
                        .offset = data.offset,
                        .size = data.range,
                    };
                }

                // Specifies layout of the uniforms (data resources) to be used
                // by this specified graphics pipeline
                if (!p_params.enable_descriptor_heaps) {
                    VkPipelineLayoutCreateInfo pipeline_layout_ci = {
                        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
                        .setLayoutCount = static_cast<uint32_t>(
                          p_params.descriptor_layouts.size()),
                        .pSetLayouts = p_params.descriptor_layouts.data(),
                        .pushConstantRangeCount =
                          static_cast<uint32_t>(push_constants.size()),
                        .pPushConstantRanges = push_constants.data(),
                    };

                    vk_check(vkCreatePipelineLayout(m_device,
                                                    &pipeline_layout_ci,
                                                    nullptr,
                                                    &m_pipeline_layout),
                             "vkCreatePipelineLayout");
                }

                VkRenderingInputAttachmentIndexInfo
                  rendering_input_attachment_index_info = {
                      .sType =
                        VK_STRUCTURE_TYPE_RENDERING_INPUT_ATTACHMENT_INDEX_INFO_KHR,
                  };

                if (p_color_attachment_index.has_value()) {
                    const auto input_attachment_index =
                      p_color_attachment_index.value();
                    rendering_input_attachment_index_info.colorAttachmentCount =
                      static_cast<uint32_t>(
                        input_attachment_index.color_attachment_inputs.size());
                    rendering_input_attachment_index_info
                      .pColorAttachmentInputIndices =
                      input_attachment_index.color_attachment_inputs.data();
                    rendering_input_attachment_index_info
                      .pDepthInputAttachmentIndex =
                      &input_attachment_index.depth_attachment_input;
                    rendering_input_attachment_index_info
                      .pStencilInputAttachmentIndex =
                      &input_attachment_index.stencil_attachment_input;
                }

                VkPipelineRenderingCreateInfo rendering_ci = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO_KHR,
                    .pNext = nullptr,
                    .colorAttachmentCount = static_cast<uint32_t>(
                      p_params.color_attachment_formats.size()),
                    .pColorAttachmentFormats =
                      reinterpret_cast<const VkFormat*>(
                        p_params.color_attachment_formats.data()),
                    .depthAttachmentFormat =
                      static_cast<VkFormat>(p_params.depth_format),
                    .stencilAttachmentFormat =
                      static_cast<VkFormat>(p_params.stencil_format),
                };

                // When enabling dynamic rendering local read, these parameters
                // need to be set to the pNext pointer
                rendering_ci.pNext = (p_color_attachment_index.has_value())
                                       ? &rendering_input_attachment_index_info
                                       : nullptr;

                VkGraphicsPipelineCreateInfo graphics_pipeline_ci = {
                    .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
                    // .pNext =
                    //   p_params.use_render_pipeline ? &rendering_ci : nullptr,
                    .pNext = nullptr,
                    .flags = 0,
                    .stageCount =
                      static_cast<uint32_t>(pipeline_shader_stages.size()),
                    .pStages = pipeline_shader_stages.data(),
                    .pVertexInputState = &vertex_input_info,
                    .pInputAssemblyState = &input_assembly,
                    .pViewportState = &viewport_state,
                    .pRasterizationState = &rasterizer_ci,
                    .pMultisampleState = &multisampling_ci,
                    .pDepthStencilState = &pipeline_deth_stencil_state_ci,
                    .pColorBlendState = &color_blending_ci,
                    .pDynamicState = (p_params.depth_stencil_enabled)
                                       ? &dynamic_state_ci
                                       : nullptr,
                    .layout = p_params.enable_descriptor_heaps
                                ? nullptr
                                : m_pipeline_layout,
                    .renderPass = p_params.renderpass,
                    .subpass = 0,
                    .basePipelineHandle = nullptr,
                    .basePipelineIndex = -1
                };

                VkPipelineCreateFlags2CreateInfo pipeline_create_flags2 = {
                    .sType =
                      VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO,
                    .pNext =
                      p_params.use_render_pipeline ? &rendering_ci : nullptr,
                    .flags = p_params.enable_descriptor_heaps
                               ? VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT
                               : 0,
                };

                // Assign the descriptor heaps struct + rendering pipeline
                // struct to next pointer chain
                if (p_params.enable_descriptor_heaps) {
                    graphics_pipeline_ci.pNext = &pipeline_create_flags2;
                }
                else if (p_params.use_render_pipeline) {
                    // If render pipeline only enabled then we assign the next
                    // pointer chain here
                    graphics_pipeline_ci.pNext = &rendering_ci;
                }

                vk::vk_check(vkCreateGraphicsPipelines(m_device,
                                                       nullptr,
                                                       1,
                                                       &graphics_pipeline_ci,
                                                       nullptr,
                                                       &m_pipeline),
                             "vkCreateGraphicsPipelines");
            }

            /**
             *
             * @brief Once a pipeline is created can be bounded to the command
             * buffer
             *
             *
             * Code Example Usage
             *
             * ```C++
             *
             * vk::pipeline graphics_pipeline(logical_device, *assume
             * pipeline_params is specified*);
             *
             * // bound to current command buffer
             * // in this example we set binding point to
             * VK_PIPELINE_BIND_POINT_GRAPHICS
             * graphics_pipeline.bind(current_command);
             * ```
             *
             * @param p_command is the current command buffer the graphics
             * pipeline is bound to
             * @param p_bind_point is the specified bind point graphics pipeline
             * is bound to.
             *
             * More info on vulkan's official
             * [docs](https://docs.vulkan.org/refpages/latest/refpages/source/vkCmdBindPipeline.html)
             */
            void bind(const VkCommandBuffer& p_command) {
                vkCmdBindPipeline(p_command,
                                  static_cast<VkPipelineBindPoint>(
                                    pipeline_bind_point::graphics),
                                  m_pipeline);
            }

            /**
             * @brief Update values of push constants
             *
             * Push constants let us send small amount of data with a small
             * limited size to the shader
             *
             * Push constants only accept up to a max of 128 bytes of push
             * constant data
             *
             * They allow for sending data to any specified shader stage (both
             * vertex and fragment) that are stored within the command buffer
             * itself
             *
             * Using push constants are commonly used when you have chunks of
             * data that may be changed every frame.
             *
             * Data that may need to be updated every frame such as camera
             * projection/view and model matrices.
             *
             * Example Code Usage:
             *
             * ```C++
             *
             * vk::pipeline graphics_pipeline(logical_device, *assume
             * pipeline_params is specified*);
             *
             * m_pipeline.push_constants(current, shader_stage::vertex, 0, 1,
             * &global_data);
             *
             * ```
             *
             * @tparam T is the type of the push constant
             * @tparam max_size parameter for controlling max of bytes to send
             *
             * @param p_current current command to push constants directly to
             * the shader
             * @param p_stage is specifying what stage of the push constants are
             * at
             * @param p_offset is specified of the beginning of the offset to
             * start from
             * @param p_range is the range of bytes of the specified push
             * constant data
             * @param p_data is the data that is represented into bytes to push
             * constants
             *
             * More info on vulkan's official
             * [docs](https://docs.vulkan.org/refpages/latest/refpages/source/vkCmdPushConstants.html)
             */
            template<typename T, size_t max_size = 128>
            void push_constant(const VkCommandBuffer& p_current,
                               const T& p_data,
                               shader_stage p_stage,
                               uint32_t p_offset) {

                // Perform compile-time checks if push constant data exceeds
                // maximum size of data to be transferred via push constant
                static_assert(sizeof(T) <= max_size,
                              "Type T exceeds max allowed size of bytes for "
                              "push constants.");

                vkCmdPushConstants(p_current,
                                   m_pipeline_layout,
                                   static_cast<VkShaderStageFlags>(p_stage),
                                   p_offset,
                                   sizeof(T),
                                   &p_data);
            }

            //! @return true if m_pipeline is valid, false if invalid
            [[nodiscard]] bool alive() const { return m_pipeline; }

            //! @return the VkPipelineLayout handle
            [[nodiscard]] VkPipelineLayout layout() const {
                return m_pipeline_layout;
            }

            //! @brief explicit cleanup performed on vk::pipeline
            void destruct() {
                if (m_pipeline_layout != nullptr) {
                    vkDestroyPipelineLayout(
                      m_device, m_pipeline_layout, nullptr);
                }
                if (m_pipeline != nullptr) {
                    vkDestroyPipeline(m_device, m_pipeline, nullptr);
                }
            }

            /**
             * @brief Directly vk::pipeline as a VkPipeline handle
             */
            operator VkPipeline() const { return m_pipeline; }

            operator VkPipeline() { return m_pipeline; }

        private:
            VkDevice m_device = nullptr;
            VkPipelineLayout m_pipeline_layout = VK_NULL_HANDLE;
            VkPipeline m_pipeline = VK_NULL_HANDLE;
        };
    };
};