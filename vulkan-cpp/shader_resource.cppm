module;

#include <vulkan/vulkan.h>
#include <span>
#include <vector>
#include <fstream>
#include <filesystem>
#include <unordered_map>

export module vk:shader_resource;

export import :types;
export import :utilities;

export namespace vk {
    inline namespace v6 {

        /**
         * @brief shader_resource acts as a unit of shader sources that a vulkan
         * graphics pipeline will associate with
         *
         * Every graphics pipeline as an associated group of shader sources with
         * their own specific shader stages they are apart of.
         *
         * @param p_device is the logical device for creating the vulkan
         * handlers
         * @param p_info is the shader_resource properties for providing shader
         * sources to load and what vertex attributes to return from this shader
         * resource
         *
         */
        class shader_resource {
        public:
            shader_resource() = default;
            shader_resource(const VkDevice& p_device,
                            std::span<const shader_source> p_sources)
              : m_device(p_device) {
                m_shader_module_handlers.resize(p_sources.size());

                std::vector<VkDescriptorSetAndBindingMappingEXT>
                  descriptor_and_binding_mappings;
                descriptor_and_binding_mappings.reserve(p_sources.size());

                // <index, mappings>
                std::unordered_map<
                  uint32_t,
                  std::vector<VkDescriptorSetAndBindingMappingEXT>>
                  descriptor_and_binding_mappings_lookup;

                std::vector<VkShaderDescriptorSetAndBindingMappingInfoEXT>
                  descriptor_mapping_infos(
                    p_sources.size(),
                    VkShaderDescriptorSetAndBindingMappingInfoEXT{
                      .sType =
                        VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT,
                      .pNext = nullptr,
                      .mappingCount = 0,
                      .pMappings = nullptr,
                    });

                for (size_t i = 0; i < p_sources.size(); i++) {
                    // Skip if next_ptr wasnt assigned
                    if (p_sources[i].next_ptr == nullptr) {
                        continue;
                    }

                    void* ptr = p_sources[i].next_ptr;
                    ext::shader_descriptor_and_binding_mapping_info*
                      mapping_info_ptr = static_cast<
                        ext::shader_descriptor_and_binding_mapping_info*>(ptr);
                    descriptor_and_binding_mappings_lookup[i].reserve(
                      mapping_info_ptr->mappings.size());

                    // Iterate all set and binding mappings
                    for (const auto& mapping : mapping_info_ptr->mappings) {
                        VkDescriptorSetAndBindingMappingEXT set_and_mappings = {
                            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT,
                            .pNext = nullptr,
                            .descriptorSet = mapping.descriptor_set,
                            .firstBinding = mapping.first_binding,
                            .bindingCount = mapping.binding_count,
                            .resourceMask = static_cast<VkSpirvResourceTypeFlagsEXT>(mapping.resource_mask),
                            .source = static_cast<VkDescriptorMappingSourceEXT>(mapping.source),
                            .sourceData = {
                                .constantOffset = {
                                    .heapOffset = mapping.source_data. constant_offset.heap_offset,
                                    .heapArrayStride = mapping.source_data. constant_offset.heap_array_stride,
                                    // .pEmbeddedStride = ..., // TODO: Add later
                                    .samplerHeapOffset = mapping.source_data. constant_offset.sampler_heap_offset,
                                    .samplerHeapArrayStride = mapping.source_data. constant_offset.sampler_heap_array_stride,
                                },
                            },
                       };

                        descriptor_and_binding_mappings_lookup[i].emplace_back(
                          set_and_mappings);
                    }

                    descriptor_mapping_infos[i] = {
                        .sType =
                          VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT,
                        .mappingCount = static_cast<uint32_t>(
                          descriptor_and_binding_mappings_lookup[i].size()),
                        .pMappings =
                          descriptor_and_binding_mappings_lookup[i].empty()
                            ? nullptr
                            : descriptor_and_binding_mappings_lookup[i].data(),
                    };
                }

                for (size_t i = 0; i < p_sources.size(); i++) {
                    shader_source shader_src = p_sources[i];
                    std::vector<char> blob =
                      compile_binary_shader_source(shader_src);

                    if (blob.empty()) {
                        m_is_resource_valid = false;
                        return;
                    }

                    std::span<char> binary(blob.begin(), blob.end());
                    VkShaderModuleCreateInfo shader_module_ci = {
                        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
                        .pNext = nullptr,
                        .codeSize = static_cast<uint32_t>(binary.size_bytes()),
                        .pCode = (const uint32_t*)binary.data()
                    };

                    // Setting m_shader_module_handlers[i]'s stage and the
                    // VkShaderModule handle altogether
                    vk_check(
                      vkCreateShaderModule(m_device,
                                           &shader_module_ci,
                                           nullptr,
                                           &m_shader_module_handlers[i].module),
                      "vkCreateShaderModule");
                    m_shader_module_handlers[i].stage = shader_src.stage;
                    m_shader_module_handlers[i].next_ptr =
                      (shader_src.next_ptr != nullptr)
                        ? &descriptor_mapping_infos[i]
                        : nullptr;
                }

                m_is_resource_valid = true;
            }

            [[nodiscard]] bool is_valid() const { return m_is_resource_valid; }

            void vertex_attributes(
              std::span<const vertex_attribute> p_attributes) {
                m_vertex_binding_attributes.resize(p_attributes.size());

                for (size_t i = 0; i < m_vertex_binding_attributes.size();
                     i++) {
                    // setting up vertex binding
                    const vertex_attribute attribute = p_attributes[i];
                    m_vertex_attributes.resize(attribute.entries.size());
                    m_vertex_binding_attributes[i] = {
                        .binding = attribute.binding,
                        .stride = attribute.stride,
                        .inputRate =
                          static_cast<VkVertexInputRate>(attribute.input_rate),
                    };

                    // then setting up the vertex attributes for the vertex data
                    // layouts
                    for (size_t j = 0; j < attribute.entries.size(); j++) {
                        const vertex_attribute_entry entry =
                          attribute.entries[j];
                        m_vertex_attributes[j] = {
                            .location = entry.location,
                            .binding = attribute.binding,
                            .format = static_cast<VkFormat>(entry.format),
                            .offset = entry.stride,
                        };
                    }
                }
            }

            //! @return the handlers of vulkan shader modules for each
            //! individual shader source loaded altogether
            [[nodiscard]] std::span<const shader_handle> handles() const {
                return m_shader_module_handlers;
            }

            //! @return vulkan data spec for vertex attributes
            [[nodiscard]] std::span<const VkVertexInputAttributeDescription>
            vertex_attributes() const {
                return m_vertex_attributes;
            }

            //! @return vulkan data spec for vertex binding attributes
            [[nodiscard]] std::span<const VkVertexInputBindingDescription>
            vertex_bind_attributes() const {
                return m_vertex_binding_attributes;
            }

            //! @brief used for explicit cleanup for this resource
            void destruct() {
                for (auto& handle : m_shader_module_handlers) {
                    if (handle.module != nullptr) {
                        vkDestroyShaderModule(m_device, handle.module, nullptr);
                    }
                }
            }

        private:
            // Reading the raw .spv binaries
            std::vector<char> read(const std::string& p_file) {
                std::vector<char> out_buffer;
                std::ifstream ins(p_file, std::ios::ate | std::ios::binary);

                if (!ins) {
                    return {};
                }

                uint32_t file_size = (uint32_t)ins.tellg();
                out_buffer.resize(file_size);
                ins.seekg(0);
                ins.read(out_buffer.data(), file_size);
                return out_buffer;
            }

            //! @brief Ensure file reads are valid before reading raw .spv
            //! binaries
            std::vector<char> compile_binary_shader_source(
              const shader_source& p_shader_source) {
                std::vector<char> binary_blob{};

                if (std::filesystem::is_regular_file(
                      p_shader_source.filename)) {
                    binary_blob = read(p_shader_source.filename);
                }

                return binary_blob;
            }

        private:
            VkDevice m_device = nullptr;
            bool m_is_resource_valid = false;
            std::vector<VkVertexInputAttributeDescription> m_vertex_attributes;
            std::vector<VkVertexInputBindingDescription>
              m_vertex_binding_attributes;
            std::vector<shader_handle> m_shader_module_handlers;
        };
    };
};