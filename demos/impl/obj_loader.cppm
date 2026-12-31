module;

#define GLFW_INCLUDE_VULKAN
#if _WIN32
#define VK_USE_PLATFORM_WIN32_KHR
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <vulkan/vulkan.h>
#else
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#endif

#include <vector>
#include <cstdint>
#include <filesystem>
#include <print>
#include <memory>
#include <unordered_map>
#include <ranges>

#include <tiny_obj_loader.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

export module obj_loader;

import vk;

template<typename T, typename... Rest>
void
hash_combine(size_t& seed, const T& v, const Rest&... rest) {
    seed ^= std::hash<T>()(v) + 0x9e3779b9 + (seed << 6) + (seed << 2);
    (hash_combine(seed, rest), ...);
}

namespace std {

    template<>
    struct hash<vk::vertex_input> {
        size_t operator()(const vk::vertex_input& vertex) const {
            size_t seed = 0;
            hash_combine(
              seed, vertex.position, vertex.color, vertex.normals, vertex.uv);
            return seed;
        }
    };
}

// Part of this demo for loading a 3D .obj model
export class obj_model {
public:
    obj_model() = default;
    obj_model(const std::filesystem::path& p_filename,
              const VkDevice& p_device,
              const vk::physical_device& p_physical) : m_device(p_device) {
        m_memory_mask = p_physical.memory_properties(vk::memory_property::device_local_bit | vk::memory_property::host_visible_bit);
        tinyobj::attrib_t attrib;
        std::vector<tinyobj::shape_t> shapes;
        std::vector<tinyobj::material_t> materials;
        std::string warn, err;

        //! @note If we return the constructor then we can check if the mesh
        //! loaded successfully
        //! @note We also receive hints if the loading is successful!
        //! @note Return default constructor automatically returns false means
        //! that mesh will return the boolean as false because it wasnt
        //! successful
        if (!tinyobj::LoadObj(&attrib,
                              &shapes,
                              &materials,
                              &warn,
                              &err,
                              p_filename.string().c_str())) {
            std::println("Could not load model from path {}",
                         p_filename.string());
            m_is_loaded = false;
            return;
        }

        std::vector<vk::vertex_input> vertices;
        std::vector<uint32_t> indices;
        std::unordered_map<vk::vertex_input, uint32_t> unique_vertices{};

        for (const auto& shape : shapes) {
            for (const auto& index : shape.mesh.indices) {
                vk::vertex_input vertex{};

                // vertices.push_back(vertex);
                if (!unique_vertices.contains(vertex)) {
                    unique_vertices[vertex] =
                      static_cast<uint32_t>(vertices.size());
                    vertices.push_back(vertex);
                }

                if (index.vertex_index >= 0) {
                    vertex.position = {
                        attrib.vertices[3 * index.vertex_index + 0],
                        attrib.vertices[3 * index.vertex_index + 1],
                        attrib.vertices[3 * index.vertex_index + 2]
                    };

                    vertex.color = {
                        attrib.colors[3 * index.vertex_index + 0],
                        attrib.colors[3 * index.vertex_index + 1],
                        attrib.colors[3 * index.vertex_index + 2]
                    };
                }

                if (index.normal_index >= 0) {
                    vertex.normals = {
                        attrib.normals[3 * index.normal_index + 0],
                        attrib.normals[3 * index.normal_index + 1],
                        attrib.normals[3 * index.normal_index + 2]
                    };
                }

                if (index.texcoord_index >= 0) {
                    vertex.uv = {
                        attrib.texcoords[2 * index.texcoord_index + 0],
                        1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
                    };
                }

                if (!unique_vertices.contains(vertex)) {
                    unique_vertices[vertex] =
                      static_cast<uint32_t>(vertices.size());
                    vertices.push_back(vertex);
                }

                indices.push_back(unique_vertices[vertex]);
            }
        }

        m_has_indices = (indices.size() > 0) ? true : false;

        if (m_has_indices) {
            m_indices_size = indices.size();
        }
        m_indices_size = vertices.size();
        m_indices_size = indices.size();

        load_vertices(vertices);
        load_indices(indices);

        m_is_loaded = true;
    }

    [[nodiscard]] bool loaded() const { return m_is_loaded; }

    [[nodiscard]] VkBuffer vertex_handle() const { return m_vertex_buffer; }

    [[nodiscard]] VkBuffer index_handle() const { return m_index_buffer; }

    [[nodiscard]] bool has_indices() const { return m_has_indices; }

    [[nodiscard]] uint32_t indices_size() const { return m_indices_size; }

    void draw(vk::command_buffer p_command) {
        if (m_has_indices) {
            p_command.draw_indexed({
                .index_count = m_indices_size,
                .instance_count = 1,
                .first_index = 0,
                .vertex_offset = 0,
                .first_instance = 0,
            });
        }
        else {
            p_command.draw({
                .vertex_count = m_indices_size,
                .instance_count = 1,
                .first_vertex = 0,
                .first_instance = 0,
            });
        }
    }

    void destruct() {
        m_vertex_buffer.destruct();
        m_index_buffer.destruct();
    }

private:
    void load_vertices(std::span<const vk::vertex_input> p_vertices) {
        vk::buffer_parameters vertex_params = {
            .memory_mask = m_memory_mask,
            .usage = vk::buffer_usage::transfer_dst_bit |
                     vk::buffer_usage::vertex_buffer_bit,
        };

        m_vertex_buffer = vk::buffer(m_device, p_vertices.size_bytes(), vertex_params);


        // perform staging

        vk::buffer_parameters staging_params = {
            .memory_mask = m_memory_mask,
            .usage = vk::buffer_usage::transfer_src_bit |
                        vk::buffer_usage::storage_buffer_bit,
        };
        vk::buffer staging_buffer(m_device, p_vertices.size_bytes(), staging_params);
        staging_buffer.transfer(p_vertices);

        // Retrieve the first queue
        // TODO: Use vk::device_queue for this
        VkQueue temp_graphics_queue = nullptr;
        uint32_t queue_family_index = 0;
        uint32_t queue_index = 0;
        vkGetDeviceQueue(m_device,
                            queue_family_index,
                            queue_index,
                            &temp_graphics_queue);

        // command_buffer_info
        vk::command_params enumerate_command_info = {
            .levels = vk::command_levels::primary,
            .queue_index = 0,
        };
        vk::command_buffer copy_command_buffer(m_device,
                                            enumerate_command_info);

        copy_command_buffer.begin(vk::command_usage::one_time_submit);

        copy_command_buffer.copy_buffer(
            staging_buffer, m_vertex_buffer, p_vertices.size_bytes());

        copy_command_buffer.end();
        VkCommandBuffer temp = copy_command_buffer;
        VkSubmitInfo submit_info{};
        submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit_info.commandBufferCount = 1;
        submit_info.pCommandBuffers = &temp;

        vkQueueSubmit(temp_graphics_queue, 1, &submit_info, nullptr);
        vkQueueWaitIdle(temp_graphics_queue);

        copy_command_buffer.destruct();

        // Cleaning up staging buffer after using it
        staging_buffer.destruct();
    }

    void load_indices(std::span<const uint32_t> p_indices) {
        vk::buffer_parameters index_params = {
            .memory_mask = m_memory_mask,
            .usage = vk::buffer_usage::index_buffer_bit,
        };

        m_index_buffer = vk::buffer(m_device, p_indices.size_bytes(), index_params);
        m_index_buffer.transfer(p_indices);
    }

private:
    VkDevice m_device;
    uint32_t m_memory_mask = 0;
    bool m_is_loaded = false;
    bool m_has_indices = false;
    uint32_t m_indices_size = 0;
    vk::buffer m_vertex_buffer{};
    vk::buffer m_index_buffer{};
};