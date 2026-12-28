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

#include <array>
#include <print>
#include <span>
#include <filesystem>
import vk;

#include <chrono>
#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>
#include <expected>
#include <ranges>
#include <algorithm>

#include <tiny_obj_loader.h>

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#endif

static VKAPI_ATTR VkBool32 VKAPI_CALL
debug_callback(
  [[maybe_unused]] VkDebugUtilsMessageSeverityFlagBitsEXT p_message_severity,
  [[maybe_unused]] VkDebugUtilsMessageTypeFlagsEXT p_message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data,
  [[maybe_unused]] void* p_user_data) {

    std::print("validation layer:\t\t{}\n\n", p_callback_data->pMessage);
    return false;
}

struct global_uniform {
    glm::mat4 model;
    glm::mat4 view;
    glm::mat4 proj;
};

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
class obj_model {
public:
    obj_model() = default;
    obj_model(const std::filesystem::path& p_filename,
              const VkDevice& p_device,
              const vk::physical_device& p_physical) {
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

        vk::buffer_parameters vertex_params = {
            .memory_mask = p_physical.memory_properties(
              vk::memory_property::device_local_bit |
              vk::memory_property::host_visible_bit),
            .usage = vk::buffer_usage::transfer_dst_bit |
                     vk::buffer_usage::vertex_buffer_bit,
        };

        vk::buffer_parameters index_params = {
            .memory_mask = p_physical.memory_properties(
              vk::memory_property::host_visible_bit |
              vk::memory_property::host_cached_bit),
            .usage = vk::buffer_usage::index_buffer_bit,
        };

        m_vertex_buffer = vk::vertex_buffer(p_device, vertices, vertex_params);
        m_index_buffer = vk::index_buffer(p_device, indices, index_params);
        m_is_loaded = true;
    }

    [[nodiscard]] bool loaded() const { return m_is_loaded; }

    [[nodiscard]] VkBuffer vertex_handle() const { return m_vertex_buffer; }

    [[nodiscard]] VkBuffer index_handle() const { return m_index_buffer; }

    [[nodiscard]] bool has_indices() const { return m_has_indices; }

    [[nodiscard]] uint32_t indices_size() const { return m_indices_size; }

    void draw(const VkCommandBuffer& p_command) {
        if (m_has_indices) {
            vkCmdDrawIndexed(p_command, m_indices_size, 1, 0, 0, 0);
        }
        else {
            vkCmdDraw(p_command, m_indices_size, 1, 0, 0);
        }
    }

    void destruct() {
        m_vertex_buffer.destruct();
        m_index_buffer.destruct();
    }

private:
    bool m_is_loaded = false;
    bool m_has_indices = false;
    uint32_t m_indices_size = 0;
    vk::vertex_buffer m_vertex_buffer{};
    vk::index_buffer m_index_buffer{};
};

std::vector<const char*>
get_instance_extensions() {
    std::vector<const char*> extension_names;
    uint32_t extension_count = 0;
    const char** required_extensions =
      glfwGetRequiredInstanceExtensions(&extension_count);

    for (uint32_t i = 0; i < extension_count; i++) {
        std::println("Required Extension = {}", required_extensions[i]);
        extension_names.emplace_back(required_extensions[i]);
    }

    extension_names.emplace_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

#if defined(__APPLE__)
    extension_names.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
    extension_names.emplace_back(
      VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME);
#endif

    return extension_names;
}

struct push_constant_data {
    uint32_t texture_index = 0;
    uint64_t global_ubo_addr = 0;
};

/**
 * @brief STBI-specific implementation of the vk::image interface
 */
class stb_image : public vk::image {
public:
    stb_image() = delete;

    stb_image(std::string_view p_path) { image_load(p_path); }

    ~stb_image() = default;

protected:
    bool image_load(std::string_view p_path) override {
        int w = 0;
        int h = 0;
        int channels = 0;

        stbi_uc* image_pixel_data =
          stbi_load(p_path.data(), &w, &h, &channels, STBI_rgb_alpha);

        if (!image_pixel_data) {
            return false;
        }

        const VkFormat texture_format =
          static_cast<VkFormat>(vk::format::r8g8b8a8_unorm);
        int bytes_per_pixel = vk::bytes_per_texture_format(texture_format);

        m_extent = {
            .width = static_cast<uint32_t>(w),
            .height = static_cast<uint32_t>(h),
        };

        // Retrieving total size of bytes of the dimensions of the image and
        // accounting for pixels of the image
        uint32_t size_bytes =
          m_extent.width * m_extent.height * bytes_per_pixel;

        // Retrieving total image size to the count of the image layers
        // uint32_t size = size_bytes * p_params.layer_count;

        m_bytes.reserve(size_bytes);
        std::span<uint8_t> bytes_view =
          std::span<uint8_t>(image_pixel_data, size_bytes);

        m_bytes.assign(bytes_view.begin(), bytes_view.end());

        stbi_image_free(image_pixel_data);

        return true;
    }

    std::span<const uint8_t> image_read() const override { return m_bytes; }

    vk::image_extent image_extent() const override { return m_extent; }

private:
    vk::image_extent m_extent{};
    std::vector<uint8_t> m_bytes{};
};

int
main() {
    //! @note Just added the some test code to test the conan-starter setup code
    if (!glfwInit()) {
        std::print("glfwInit could not be initialized!\n");
        return -1;
    }

    if (!glfwVulkanSupported()) {
        std::print("GLFW: Vulkan is not supported!");
        return -1;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    int width = 800;
    int height = 600;
    std::string title = "Hello Window";
    GLFWwindow* window =
      glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);

    glfwMakeContextCurrent(window);

    std::array<const char*, 1> validation_layers = {
        "VK_LAYER_KHRONOS_validation",
    };

    // setting up extensions
    std::vector<const char*> global_extensions = get_instance_extensions();

    vk::debug_message_utility debug_callback_info = {
        // .severity essentially takes in vk::message::verbose,
        // vk::message::warning, vk::message::error
        .severity =
          vk::message::verbose | vk::message::warning | vk::message::error,
        // .message_type essentially takes in vk::debug. Like:
        // vk::debug::general, vk::debug::validation, vk::debug::performance
        .message_type =
          vk::debug::general | vk::debug::validation | vk::debug::performance,
        .callback = debug_callback
    };

    vk::application_params config = {
        .name = "vulkan instance",
        .version = vk::api_version::vk_1_4, // set specific vulkan version
        .validations =
          validation_layers, // .validation takes in a std::span<const char*>
        .extensions =
          global_extensions // .extensions also takes in std::span<const char*>
    };

    // 1. Setting up vk instance
    vk::instance api_instance(config, debug_callback_info);

    if (api_instance.alive()) {
        std::println("\napi_instance alive and initiated!!!");
    }

    // setting up physical device

#if defined(_WIN32) || defined(__WIN32__)
    std::expected<vk::physical_device, VkResult> res =
      api_instance.enumerate_physical_device(vk::physical_gpu::discrete);
#endif

#if __APPLE__
    std::expected<vk::physical_device, VkResult> res =
      api_instance.enumerate_physical_device(vk::physical_gpu::integrated);
#endif
    vk::physical_device physical_device = res.value();

    // setting up logical device
    std::array<float, 1> priorities = { 0.f };

#if defined(__APPLE__)
    std::array<const char*, 3> extensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        "VK_KHR_portability_subset",
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
    };
#else
    std::array<const char*, 2> extensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
    };
#endif

    std::array<vk::format, 3> format_support = {
        vk::format::d32_sfloat,
        vk::format::d32_sfloat_s8_uint,
        vk::format::d24_unorm_s8_uint
    };

    // We provide a selection of format support that we want to check is
    // supported on current hardware device.
    VkFormat depth_format =
      physical_device.request_depth_format(format_support);

    vk::device_features device_features{
        vk::dynamic_rendering_feature{ {
          .dynamicRendering = true,
        } },
        vk::descriptor_indexing_feature{ {
          .shaderSampledImageArrayNonUniformIndexing = true,
          .descriptorBindingSampledImageUpdateAfterBind = true,
          .descriptorBindingPartiallyBound = true,
          .descriptorBindingVariableDescriptorCount = true,
          .runtimeDescriptorArray = true,
        } },
        vk::buffer_device_address{ {
          .bufferDeviceAddress = true,
        } },
        vk::synchronization2{ {
          .synchronization2 = true,
        } },
        vk::descriptor_heaps{
          {
            .descriptorHeap = true,
          },
        },
    };

    vk::device_params logical_device_params = {
        .features = device_features.data(),
        .queue_priorities = priorities,
        .extensions = extensions,
        // .queue_family_index = queue_indices.graphics,
        .queue_family_index = 0,
    };

    vk::device logical_device(physical_device, logical_device_params);

    // Retrieve the descriptor heap properties for what parameters are allowed
    // on the physical device (hardware support). using heap_properties_feature
    // = vk::feature_trait<VkPhysicalDeviceDescriptorHeapPropertiesEXT,
    // VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT>;
    using heap_properties_feature = vk::feature_trait<
      VkPhysicalDeviceDescriptorHeapPropertiesEXT,
      VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT>;

    heap_properties_feature heap_properties = {
        VkPhysicalDeviceDescriptorHeapPropertiesEXT{}
    };

    vk::surface window_surface(api_instance, window);

    vk::surface_params surface_properties =
      physical_device.request_surface(window_surface);

    vk::swapchain_params enumerate_swapchain_settings = {
        .width = static_cast<uint32_t>(width),
        .height = static_cast<uint32_t>(height),
        .present_index = 0,
    };

    vk::swapchain main_swapchain(logical_device,
                                 window_surface,
                                 enumerate_swapchain_settings,
                                 surface_properties);

    if (!main_swapchain.alive()) {
        std::println("main_swapchain is nullptr!!!");
        return -1;
    }

    // querying presentable images
    std::span<const VkImage> images = main_swapchain.get_images();
    uint32_t image_count = static_cast<uint32_t>(images.size());

    // Creating Images
    std::vector<vk::sample_image> swapchain_images(image_count);
    std::vector<vk::sample_image> swapchain_depth_images(image_count);

    VkExtent2D swapchain_extent = surface_properties.capabilities.currentExtent;

    // Setting up the images
    for (uint32_t i = 0; i < swapchain_images.size(); i++) {
        vk::image_params swapchain_image_config = {
            .extent = { .width = swapchain_extent.width,
                        .height = swapchain_extent.height, },
            .format = surface_properties.format.format,
            .memory_mask = physical_device.memory_properties(
              vk::memory_property::device_local_bit),
            .usage = vk::image_usage::color_attachment_bit,
        };

        swapchain_images[i] =
          vk::sample_image(logical_device, images[i], swapchain_image_config);

        vk::image_params image_config = {
            .extent = {
                .width = swapchain_extent.width,
                .height = swapchain_extent.height,
            },
            .format = depth_format,
            .memory_mask = physical_device.memory_properties(
              vk::memory_property::device_local_bit),
            .aspect_mask = vk::image_aspect_flags::depth_bit,
            .usage = vk::image_usage::depth_stencil_bit,
        };
        swapchain_depth_images[i] =
          vk::sample_image(logical_device, image_config);
    }

    // setting up command buffers
    std::vector<vk::command_buffer> swapchain_command_buffers(image_count);
    for (size_t i = 0; i < swapchain_command_buffers.size(); i++) {
        vk::command_params settings = {
            .levels = vk::command_levels::primary,
            .queue_index = 0,
            .flags = vk::command_pool_flags::reset,
        };

        swapchain_command_buffers[i] =
          vk::command_buffer(logical_device, settings);
    }

    // setting up presentation queue to display commands to the screen
    vk::queue_params enumerate_present_queue{
        .family = 0,
        .index = 0,
    };
    vk::device_present_queue presentation_queue(
      logical_device, main_swapchain, enumerate_present_queue);

    // gets set with the renderpass
    std::array<float, 4> color = { 0.f, 0.5f, 0.5f, 1.f };

    // Enable for descriptor heaps
    const VkDeviceSize image_size = std::max<VkDeviceSize>(heap_properties.imageDescriptorSize, 32);
    // const uint64_t image_descriptor_size = static_cast<uint64_t>(image_size);
    const uint64_t image_descriptor_size = 32;

    uint64_t imageHeapOffset = 0;
    uint64_t samplerHeapOffset = 0;
    std::array<vk::ext::shader_descriptor_and_binding_mapping, 1> set_and_binding_mappings = {
        // layout(set = 0, binding = 1) uniform sampler2D textures_array[];
        vk::ext::shader_descriptor_and_binding_mapping{
            .descriptor_set = 0,
            .first_binding = 1,
            .binding_count = 1,
            .resource_mask = vk::ext::spirv_resource_flags::combined_sampled_image_bit,
            .source = vk::ext::descriptor_mapping_source::heap_with_constant_offset,
            .source_data = {
                .constant_offset = {
                    .heap_offset = static_cast<uint32_t>(imageHeapOffset),
                    .heap_array_stride = static_cast<uint32_t>(image_descriptor_size),
                    .sampler_heap_offset = static_cast<uint32_t>(samplerHeapOffset),
                    .sampler_heap_array_stride = static_cast<uint32_t>(heap_properties.samplerDescriptorSize),
                },
            },
        },
    };

    vk::ext::shader_descriptor_and_binding_mapping_info descriptor_and_binding_mappings = {
        .mappings = set_and_binding_mappings,
    };

    // Loading graphics pipeline
    std::array<vk::shader_source, 2> shader_sources = {
        vk::shader_source{
          .filename =
            "shader_samples/sample9-buffer-device-address/test.vert.spv",
          .stage = vk::shader_stage::vertex,
          .next_ptr = nullptr,
        },
        vk::shader_source{
          .filename =
            "shader_samples/sample9-buffer-device-address/test.frag.spv",
          .stage = vk::shader_stage::fragment,
          .next_ptr = &descriptor_and_binding_mappings,
        },
    };

    // To render triangle, we do not need to set any vertex attributes
    vk::shader_resource geometry_resource(logical_device, shader_sources);

    // Setting up vertex attributes in the test shaders
    std::array<vk::vertex_attribute_entry, 4> attribute_entries = {
        vk::vertex_attribute_entry{
          .location = 0,
          .format = vk::format::rgb32_sfloat,
          .stride = offsetof(vk::vertex_input, position),
        },
        vk::vertex_attribute_entry{
          .location = 1,
          .format = vk::format::rgb32_sfloat,
          .stride = offsetof(vk::vertex_input, color),
        },
        vk::vertex_attribute_entry{
          .location = 2,
          .format = vk::format::rg32_sfloat,
          .stride = offsetof(vk::vertex_input, uv),
        },
        vk::vertex_attribute_entry{
          .location = 3,
          .format = vk::format::rgb32_sfloat,
          .stride = offsetof(vk::vertex_input, normals),
        }
    };

    std::array<vk::vertex_attribute, 1> attributes = {
        vk::vertex_attribute{
          .binding = 0,
          .entries = attribute_entries,
          .stride = sizeof(vk::vertex_input),
          .input_rate = vk::input_rate::vertex,
        },
    };
    geometry_resource.vertex_attributes(attributes);

    std::vector<vk::descriptor_entry> entries_set1 = {
        vk::descriptor_entry{
            // layout (set = 0, binding = 1) uniform sampler2D textures[];
            .type = vk::descriptor_type::combined_image_sampler,
            .binding_point = {
                .binding = 1,
                .stage = vk::shader_stage::fragment,
            },
            .descriptor_count = 1,
            .flags = vk::descriptor_bind_flags::partially_bound_bit |
                     vk::descriptor_bind_flags::variable_descriptor_count_bit |
                     vk::descriptor_bind_flags::update_after_bind,
        }
    };

    uint32_t max_descriptor = 1;
    vk::descriptor_layout set1_layout = {
        .slot = 0,               // indicate specific descriptor slot 0
        .max_sets = image_count, // max descriptors to allocate
        .entries = entries_set1, // descriptor layout entries description
        .descriptor_counts = std::span<const uint32_t>(&max_descriptor, 1),
    };

    vk::descriptor_resource set1_resource(
      logical_device,
      set1_layout,
      vk::descriptor_layout_flags::update_after_bind_pool);

    std::array<VkDescriptorSetLayout, 1> layouts = {
        set1_resource.layout(),
    };

    std::array<vk::color_blend_attachment_state, 1> color_blend_attachments = {
        vk::color_blend_attachment_state{},
    };

    std::array<vk::dynamic_state, 2> dynamic_states = {
        vk::dynamic_state::viewport, vk::dynamic_state::scissor
    };

    vk::shader_stage stage =
      vk::shader_stage::vertex | vk::shader_stage::fragment;
    vk::push_constant_range range = {
        .stage = stage,
        .offset = 0,
        .range = sizeof(push_constant_data),
    };

    /*
    std::array<VkDescriptorSetAndBindingMappingEXT, 3> setAndBindingMappings = {
        // UNIFORM_BUFFER,
        // SAMPLED_IMAGE,
        // SAMPLER with VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT
    };
    VkShaderDescriptorSetAndBindingMappingInfoEXT descriptorSetAndBindingMappingInfo{
        .sType = VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT,
        .mappingCount = static_cast<uint32_t>(setAndBindingMappings.size()),
        .pMappings = setAndBindingMappings.data()
    };
    shaderStages[0].pNext = &descriptorSetAndBindingMappingInfo;
    shaderStages[1].pNext = &descriptorSetAndBindingMappingInfo;

    VkPipelineCreateFlags2CreateInfo pipelineCreateFlags2CI{
        .sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO,
        .pNext = &pipelineRenderingCreateInfo,
        .flags = VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT
    };
    pipelineCI.pNext = &pipelineCreateFlags2CI;
    */

    auto color_format =
      static_cast<vk::format>(surface_properties.format.format);
    vk::pipeline_params pipeline_configuration = {
        .use_render_pipeline = true,
        .enable_descriptor_heaps = true,
        .color_attachment_formats = std::span<vk::format>(&color_format, 1),
        .depth_format = static_cast<vk::format>(depth_format),
        .stencil_format = static_cast<vk::format>(depth_format),
        .renderpass = nullptr,
        .shader_modules = geometry_resource.handles(),
        .vertex_attributes = geometry_resource.vertex_attributes(),
        .vertex_bind_attributes = geometry_resource.vertex_bind_attributes(),
        // .descriptor_layouts = layouts, // not needed when using descriptor heaps
        .color_blend = {
            .attachments = color_blend_attachments,
        },
        .depth_stencil_enabled = true,
        .dynamic_states = dynamic_states,
        .push_constants = std::span<const vk::push_constant_range>(&range, 1),
    };
    vk::pipeline main_graphics_pipeline(logical_device, pipeline_configuration);

    obj_model test_model(std::filesystem::path("asset_samples/viking_room.obj"),
                         logical_device,
                         physical_device);

    vk::buffer_parameters uniform_params = {
        .memory_mask =
          physical_device.memory_properties(static_cast<vk::memory_property>(
            vk::memory_property::host_visible_bit |
            vk::memory_property::host_cached_bit)),
        .usage = vk::buffer_usage::uniform_buffer_bit |
                 vk::buffer_usage::shader_device_address_bit,
        .allocate_flags = vk::memory_allocate_flags::device_address_bit_khr,
    };
    vk::dyn::buffer test_ubo =
      vk::dyn::buffer(logical_device, sizeof(global_uniform), uniform_params);

    stb_image img = stb_image("asset_samples/viking_room.png");
    vk::texture texture1(
      logical_device,
      &img,
      physical_device.memory_properties(vk::memory_property::host_visible_bit |
                                        vk::memory_property::host_cached_bit));

    // Setting the texture sampler/image view to descriptor resource
    std::array<vk::write_image, 1> samplers = {
        vk::write_image{
          .sampler = texture1.image().sampler(),
          .view = texture1.image().image_view(),
          .layout = vk::image_layout::shader_read_only_optimal,
        },
    };

    std::array<vk::write_image_descriptor, 1> set1_samples = {
        vk::write_image_descriptor{
          .dst_binding = 1,
          .sample_images = samplers,
        }
    };

    // set1_resource.update({}, set1_samples);

    const VkDeviceSize resource_heap_size = 64 * 1024;
    const VkDeviceSize sampler_heap_size = 16 * 1024;

    // Replace vk::descriptor_resource using descriptor heaps (buffer handle).
    vk::buffer_parameters heap_params = {
        .memory_mask = physical_device.memory_properties(
          vk::memory_property::host_visible_bit |
          vk::memory_property::host_coherent_bit),
        .usage = vk::buffer_usage::descriptor_heap_bit |
                 vk::buffer_usage::shader_device_address_bit,
        .allocate_flags = vk::memory_allocate_flags::device_address_bit_khr,
    };
    vk::dyn::buffer descriptor_heap_buffer =
      vk::dyn::buffer(logical_device, resource_heap_size, heap_params);
    vk::dyn::buffer sample_heap_buffer =
      vk::dyn::buffer(logical_device, sampler_heap_size, heap_params);
    
    const auto props2 = physical_device.properties(
      vk::v2::physical_device_properties{ .next_ptr = &heap_properties });

    // Write Descriptor Heap Samplers
    std::array<vk::sampler_info, 1> sampler_infos = {
        vk::sampler_info{
            .filter = {
                .min = VK_FILTER_LINEAR,
                .max = VK_FILTER_LINEAR,
            },
            .address_mode_u = vk::sampler_address_mode::repeat,
            .address_mode_v = vk::sampler_address_mode::repeat,
            .address_mode_w = vk::sampler_address_mode::repeat,
        },
    };

    std::array<vk::ext::host_address_range, 1> sampler_ranges = {
        vk::ext::host_address_range{
            .address = nullptr,
            .size    = heap_properties.samplerDescriptorSize,
        },
    };

    sample_heap_buffer.write_sampler_descriptors(sampler_infos, sampler_ranges);

    // Write Descriptor Heap Resources
    std::array<vk::ext::resource_descriptor_info, 1> resource_descriptors = {
        // vk::ext::resource_descriptor_info{
        //     .type = vk::descriptor_type::uniform,
        //     .data = {
        //         .address_range = {
        //             .address = test_ubo.get_device_address(),
        //             .size = sizeof(global_uniform),
        //         },
        //     },
        // },
        vk::ext::resource_descriptor_info{
            // .type = vk::descriptor_type::combined_image_sampler,
            .type = vk::descriptor_type::sampled_only_image,
            .data = {
                .image = {
                    .flags = 0,
                    .image =texture1.image(),
                    .layout = vk::image_layout::shader_read_only_optimal,
                    .view_type = VK_IMAGE_VIEW_TYPE_2D,
                    .format = VK_FORMAT_R8G8B8A8_UNORM,
                    .components = {},
                    .aspect_flags = vk::image_aspect_flags::color_bit,
                    .subresource_range = {
                        .aspect_mask = vk::image_aspect_flags::color_bit,
                    },
                },
            },
        },
    };

    std::vector<std::byte> staging(image_descriptor_size);

    std::array<std::span<std::byte>, 1> res_slots = {
        std::span<std::byte>(staging.data(), image_descriptor_size),
    };

    descriptor_heap_buffer.write_resource_descriptors<std::span<std::byte>>(
      resource_descriptors, res_slots);
    
    descriptor_heap_buffer.transfer<std::byte>(staging, 0);

    VkClearValue clear_color = {
        { 0.f, 0.5f, 0.5f, 1.f },
    };

    VkClearValue depth_value = {
        .depthStencil = { .depth = 1.f, .stencil = 0 },
    };

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        uint32_t current_frame = presentation_queue.acquire_next_image();
        vk::command_buffer current = swapchain_command_buffers[current_frame];

        current.begin(vk::command_usage::simulatneous_use_bit);

        // Because dynamic rendering does not automatically handle layout
        // transitions These memory barriers set the color and depth images for
        // the output

        // pipeline barrier for color attachment to transition from undefined to
        // color optimal layout
        vk::v2::image_memory_barrier color_memory_barrier = {
            .image = swapchain_images[current_frame],
            .src_stage_mask  = vk::v2::pipeline_stage_flags::top_of_pipe,
            .src_access_mask = vk::v2::access_flags::memory_read_bit,
            .dst_stage_mask  = vk::v2::pipeline_stage_flags::color_attachment_output,
            .dst_access_mask = vk::v2::access_flags::color_attachment_write_bit,
            .old_layout = vk::image_layout::undefined,
            .new_layout      = vk::image_layout::color_optimal,
            .subresource_range = {
                .aspect_mask = vk::image_aspect_flags::color_bit,
            },
        };
        current.pipeline_barriers(std::views::single(color_memory_barrier));

        // pipeline barrier for depth attachment to transition from undefined to
        // depth optimal layout
        vk::v2::image_memory_barrier image_depth_memory_barrier = {
            .image = swapchain_depth_images[current_frame],
            .src_stage_mask  = vk::v2::pipeline_stage_flags::top_of_pipe,
            .src_access_mask = vk::v2::access_flags::memory_read_bit,
            .dst_stage_mask  = vk::v2::pipeline_stage_flags::early_fragment_shader_bit,
            .dst_access_mask = vk::v2::access_flags::depth_stencil_attachment_write_bit,
            .old_layout      = vk::image_layout::undefined,
            .new_layout      = vk::image_layout::depth_stencil_optimal,
            .subresource_range = {
                .aspect_mask = vk::image_aspect_flags::depth_bit | vk::image_aspect_flags::stencil_bit,
            },
        };
        current.pipeline_barriers(
          std::views::single(image_depth_memory_barrier));

        vk::rendering_attachment color_render_attachment = {
            .image_view = swapchain_images[current_frame].image_view(),
            .layout = vk::image_layout::color_optimal,
            .resolve_mode = vk::resolved_mode_flags::none,
            .resolve_image_view = nullptr,
            .resolve_image_layout = vk::image_layout::undefined,
            .load = vk::attachment_load::clear,
            .store = vk::attachment_store::store,
            .clear_values = clear_color
        };

        vk::rendering_attachment depth_stencil_attachment = {
            .image_view = swapchain_depth_images[current_frame].image_view(),
            .layout = vk::image_layout::depth_stencil_optimal,
            .resolve_mode = vk::resolved_mode_flags::none,
            .resolve_image_view = nullptr,
            .resolve_image_layout = vk::image_layout::undefined,
            .load = vk::attachment_load::clear,
            .store = vk::attachment_store::store,
            .depth_values = depth_value
        };

        vk::rendering_begin_parameters begin_params = {
            .render_area = { { 0, 0 },
                             {
                               swapchain_extent.width,
                               swapchain_extent.height,
                             }, },
            .layer_count = 1,
            .color_attachments = std::span<const vk::rendering_attachment>(
              &color_render_attachment, 1),
            .depth_attachment = depth_stencil_attachment,
            .stencil_attachment = depth_stencil_attachment,
        };

        vk::viewport_params viewport = {
            .x = 0.0f,
            .y = 0.0f,
            .width = static_cast<float>(swapchain_extent.width),
            .height = static_cast<float>(swapchain_extent.height),
            .min_depth = 0.0f,
            .max_depth = 1.0f,
        };
        current.set_viewport(std::views::single(viewport), 0);

        vk::scissor_params scissor = {
            .offset = { 0, 0 },
            .extent = swapchain_extent,
        };

        current.set_scissor(std::views::single(scissor), 0);

        current.begin_rendering(begin_params);

        main_graphics_pipeline.bind(current);

        const VkBuffer vertex = test_model.vertex_handle();
        uint64_t offset = 0;
        current.bind_vertex_buffers(std::views::single(vertex),
                                    std::views::single(offset));

        if (test_model.has_indices()) {
            current.bind_index_buffers32(test_model.index_handle());
        }

        static auto start_time = std::chrono::high_resolution_clock::now();

        auto current_time = std::chrono::high_resolution_clock::now();
        float time = std::chrono::duration<float, std::chrono::seconds::period>(
                       current_time - start_time)
                       .count();

        // We set the uniforms and then we offload that to the GPU
        global_uniform ubo = {
            .model = glm::rotate(glm::mat4(1.0f),
                                 time * glm::radians(90.0f),
                                 glm::vec3(0.0f, 0.0f, 1.0f)),
            .view = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f),
                                glm::vec3(0.0f, 0.0f, 0.0f),
                                glm::vec3(0.0f, 0.0f, 1.0f)),
            .proj = glm::perspective(glm::radians(45.0f),
                                     (float)swapchain_extent.width /
                                       (float)swapchain_extent.height,
                                     0.1f,
                                     10.0f)
        };
        ubo.proj[1][1] *= -1;

        test_ubo.transfer<global_uniform>(std::views::single(ubo));

        const uint64_t ubo_address = test_ubo.get_device_address();
        push_constant_data push = {
            .texture_index = 0,
            .global_ubo_addr = ubo_address,
        };
        // main_graphics_pipeline.push_constant<push_constant_data>(
        //   current, push, stage, 0);

        auto vkCmdPushDataEXT = reinterpret_cast<PFN_vkCmdPushDataEXT>(
            vkGetDeviceProcAddr(logical_device, "vkCmdPushDataEXT"));

        VkPushDataInfoEXT push_data_info{
            .sType = VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT,
            .pNext = nullptr,
            .offset = 0,
            .data = {
                .address = &push,
                .size = sizeof(push),
            },
        };

        if (vkCmdPushDataEXT) {
            vkCmdPushDataEXT(current, &push_data_info);
        }

        // const VkDescriptorSet set1 = set1_resource;
        // current.bind_descriptors(main_graphics_pipeline.layout(),
        //                          VK_PIPELINE_BIND_POINT_GRAPHICS,
        //                          std::span<const VkDescriptorSet>(&set1, 1));

        const uint64_t res_size = descriptor_heap_buffer.size_bytes();
        vk::ext::heap_info res_bind_heap = {
            .heap_range = {
                .address = descriptor_heap_buffer.get_device_address(),
                .size = res_size,
            },
            .reserve_range_offset = res_size - heap_properties.minResourceHeapReservedRange,
            .reserve_range_size = heap_properties.minResourceHeapReservedRange,
        };
        current.bind_resource_heap(res_bind_heap);

        const uint64_t sampler_size = sample_heap_buffer.size_bytes();
        vk::ext::heap_info res_bind_sampler = {
            .heap_range = {
                .address = sample_heap_buffer.get_device_address(),
                .size = sampler_size,
            },
            .reserve_range_offset = sampler_size - heap_properties.minResourceHeapReservedRange,
            .reserve_range_size = heap_properties.minResourceHeapReservedRange,
        };
        current.bind_sampler_heap(res_bind_sampler);

        test_model.draw(current);

        current.end_rendering();

        // pipeline barrier for color attachment to transition from color
        // optimal to present src layout reusing image_memory_barrier variable
        // to set the new layout transition for the color attachment
        color_memory_barrier = {
            .image = swapchain_images[current_frame],
            .src_stage_mask  = vk::v2::pipeline_stage_flags::color_attachment_output,
            .src_access_mask = vk::v2::access_flags::color_attachment_write_bit,
            .dst_stage_mask  = vk::v2::pipeline_stage_flags::bottom_of_pipe,
            .dst_access_mask = vk::v2::access_flags::memory_read_bit,
            .old_layout = vk::image_layout::color_optimal,
            .new_layout      = vk::image_layout::present_src_khr,
            .subresource_range = {
                .aspect_mask = vk::image_aspect_flags::color_bit,
            },
        };
        current.pipeline_barriers(std::views::single(color_memory_barrier));

        current.end();

        // Submitting and then presenting to the screen
        std::array<const VkCommandBuffer, 1> commands = { current };
        presentation_queue.submit_async(commands);
        presentation_queue.present_frame(current_frame);
    }

    logical_device.wait();
    main_swapchain.destruct();

    texture1.destruct();
    set1_resource.destruct();
    test_ubo.reset();
    descriptor_heap_buffer.reset();
    sample_heap_buffer.reset();
    test_model.destruct();

    geometry_resource.destruct();
    main_graphics_pipeline.destruct();

    for (auto& command : swapchain_command_buffers) {
        command.destruct();
    }

    for (auto& image : swapchain_images) {
        image.destruct();
    }

    for (auto& image : swapchain_depth_images) {
        image.destruct();
    }

    presentation_queue.destruct();

    logical_device.destruct();
    window_surface.destruct();
    glfwDestroyWindow(window);
    return 0;
}
