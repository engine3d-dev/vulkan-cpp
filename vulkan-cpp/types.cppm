module;

#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan.h>
#include <string>
#include <span>
#include <array>
#include <filesystem>
#include <glm/glm.hpp>

export module vk:types;

import :feature_extensions;

export namespace vk {
    inline namespace v6 {
        enum class format : uint32_t {
            // Core Formats
            undefined = VK_FORMAT_UNDEFINED,
            r4g4_unorm_pack8 = VK_FORMAT_R4G4_UNORM_PACK8,
            r4g4b4a4_unorm_pack16 = VK_FORMAT_R4G4B4A4_UNORM_PACK16,
            b4g4r4a4_unorm_pack16 = VK_FORMAT_B4G4R4A4_UNORM_PACK16,
            r5g6b5_unorm_pack16 = VK_FORMAT_R5G6B5_UNORM_PACK16,
            b5g6r5_unorm_pack16 = VK_FORMAT_B5G6R5_UNORM_PACK16,
            r5g5b5a1_unorm_pack16 = VK_FORMAT_R5G5B5A1_UNORM_PACK16,
            b5g5r5a1_unorm_pack16 = VK_FORMAT_B5G5R5A1_UNORM_PACK16,
            a1r5g5b5_unorm_pack16 = VK_FORMAT_A1R5G5B5_UNORM_PACK16,
            r8_unorm = VK_FORMAT_R8_UNORM,
            r8_snorm = VK_FORMAT_R8_SNORM,
            r8_uscaled = VK_FORMAT_R8_USCALED,
            r8_sscaled = VK_FORMAT_R8_SSCALED,
            r8_uint = VK_FORMAT_R8_UINT,
            r8_sint = VK_FORMAT_R8_SINT,
            r8_srgb = VK_FORMAT_R8_SRGB,
            r8g8_unorm = VK_FORMAT_R8G8_UNORM,
            r8g8_snorm = VK_FORMAT_R8G8_SNORM,
            r8g8_uscaled = VK_FORMAT_R8G8_USCALED,
            r8g8_sscaled = VK_FORMAT_R8G8_SSCALED,
            r8g8_uint = VK_FORMAT_R8G8_UINT,
            r8g8_sint = VK_FORMAT_R8G8_SINT,
            r8g8_srgb = VK_FORMAT_R8G8_SRGB,
            r8g8b8_unorm = VK_FORMAT_R8G8B8_UNORM,
            r8g8b8_snorm = VK_FORMAT_R8G8B8_SNORM,
            r8g8b8_uscaled = VK_FORMAT_R8G8B8_USCALED,
            r8g8b8_sscaled = VK_FORMAT_R8G8B8_SSCALED,
            r8g8b8_uint = VK_FORMAT_R8G8B8_UINT,
            r8g8b8_sint = VK_FORMAT_R8G8B8_SINT,
            r8g8b8_srgb = VK_FORMAT_R8G8B8_SRGB,
            b8g8r8_unorm = VK_FORMAT_B8G8R8_UNORM,
            b8g8r8_snorm = VK_FORMAT_B8G8R8_SNORM,
            b8g8r8_uscaled = VK_FORMAT_B8G8R8_USCALED,
            b8g8r8_sscaled = VK_FORMAT_B8G8R8_SSCALED,
            b8g8r8_uint = VK_FORMAT_B8G8R8_UINT,
            b8g8r8_sint = VK_FORMAT_B8G8R8_SINT,
            b8g8r8_srgb = VK_FORMAT_B8G8R8_SRGB,
            r8g8b8a8_unorm = VK_FORMAT_R8G8B8A8_UNORM,
            r8g8b8a8_snorm = VK_FORMAT_R8G8B8A8_SNORM,
            r8g8b8a8_uscaled = VK_FORMAT_R8G8B8A8_USCALED,
            r8g8b8a8_sscaled = VK_FORMAT_R8G8B8A8_SSCALED,
            r8g8b8a8_uint = VK_FORMAT_R8G8B8A8_UINT,
            r8g8b8a8_sint = VK_FORMAT_R8G8B8A8_SINT,
            r8g8b8a8_srgb = VK_FORMAT_R8G8B8A8_SRGB,
            b8g8r8a8_unorm = VK_FORMAT_B8G8R8A8_UNORM,
            b8g8r8a8_snorm = VK_FORMAT_B8G8R8A8_SNORM,
            b8g8r8a8_uscaled = VK_FORMAT_B8G8R8A8_USCALED,
            b8g8r8a8_sscaled = VK_FORMAT_B8G8R8A8_SSCALED,
            b8g8r8a8_uint = VK_FORMAT_B8G8R8A8_UINT,
            b8g8r8a8_sint = VK_FORMAT_B8G8R8A8_SINT,
            b8g8r8a8_srgb = VK_FORMAT_B8G8R8A8_SRGB,
            a8b8g8r8_unorm_pack32 = VK_FORMAT_A8B8G8R8_UNORM_PACK32,
            a8b8g8r8_snorm_pack32 = VK_FORMAT_A8B8G8R8_SNORM_PACK32,
            a8b8g8r8_uscaled_pack32 = VK_FORMAT_A8B8G8R8_USCALED_PACK32,
            a8b8g8r8_sscaled_pack32 = VK_FORMAT_A8B8G8R8_SSCALED_PACK32,
            a8b8g8r8_uint_pack32 = VK_FORMAT_A8B8G8R8_UINT_PACK32,
            a8b8g8r8_sint_pack32 = VK_FORMAT_A8B8G8R8_SINT_PACK32,
            a8b8g8r8_srgb_pack32 = VK_FORMAT_A8B8G8R8_SRGB_PACK32,
            a2r10g10b10_unorm_pack32 = VK_FORMAT_A2R10G10B10_UNORM_PACK32,
            a2r10g10b10_snorm_pack32 = VK_FORMAT_A2R10G10B10_SNORM_PACK32,
            a2r10g10b10_uscaled_pack32 = VK_FORMAT_A2R10G10B10_USCALED_PACK32,
            a2r10g10b10_sscaled_pack32 = VK_FORMAT_A2R10G10B10_SSCALED_PACK32,
            a2r10g10b10_uint_pack32 = VK_FORMAT_A2R10G10B10_UINT_PACK32,
            a2r10g10b10_sint_pack32 = VK_FORMAT_A2R10G10B10_SINT_PACK32,
            a2b10g10r10_unorm_pack32 = VK_FORMAT_A2B10G10R10_UNORM_PACK32,
            a2b10g10r10_snorm_pack32 = VK_FORMAT_A2B10G10R10_SNORM_PACK32,
            a2b10g10r10_uscaled_pack32 = VK_FORMAT_A2B10G10R10_USCALED_PACK32,
            a2b10g10r10_sscaled_pack32 = VK_FORMAT_A2B10G10R10_SSCALED_PACK32,
            a2b10g10r10_uint_pack32 = VK_FORMAT_A2B10G10R10_UINT_PACK32,
            a2b10g10r10_sint_pack32 = VK_FORMAT_A2B10G10R10_SINT_PACK32,
            r16_unorm = VK_FORMAT_R16_UNORM,
            r16_snorm = VK_FORMAT_R16_SNORM,
            r16_uscaled = VK_FORMAT_R16_USCALED,
            r16_sscaled = VK_FORMAT_R16_SSCALED,
            r16_uint = VK_FORMAT_R16_UINT,
            r16_sint = VK_FORMAT_R16_SINT,
            r16_sfloat = VK_FORMAT_R16_SFLOAT,
            r16g16_unorm = VK_FORMAT_R16G16_UNORM,
            r16g16_snorm = VK_FORMAT_R16G16_SNORM,
            r16g16_uscaled = VK_FORMAT_R16G16_USCALED,
            r16g16_sscaled = VK_FORMAT_R16G16_SSCALED,
            r16g16_uint = VK_FORMAT_R16G16_UINT,
            r16g16_sint = VK_FORMAT_R16G16_SINT,
            r16g16_sfloat = VK_FORMAT_R16G16_SFLOAT,
            r16g16b16_unorm = VK_FORMAT_R16G16B16_UNORM,
            r16g16b16_snorm = VK_FORMAT_R16G16B16_SNORM,
            r16g16b16_uscaled = VK_FORMAT_R16G16B16_USCALED,
            r16g16b16_sscaled = VK_FORMAT_R16G16B16_SSCALED,
            r16g16b16_uint = VK_FORMAT_R16G16B16_UINT,
            r16g16b16_sint = VK_FORMAT_R16G16B16_SINT,
            r16g16b16_sfloat = VK_FORMAT_R16G16B16_SFLOAT,
            r16g16b16a16_unorm = VK_FORMAT_R16G16B16A16_UNORM,
            r16g16b16a16_snorm = VK_FORMAT_R16G16B16A16_SNORM,
            r16g16b16a16_uscaled = VK_FORMAT_R16G16B16A16_USCALED,
            r16g16b16a16_sscaled = VK_FORMAT_R16G16B16A16_SSCALED,
            r16g16b16a16_uint = VK_FORMAT_R16G16B16A16_UINT,
            r16g16b16a16_sint = VK_FORMAT_R16G16B16A16_SINT,
            r16g16b16a16_sfloat = VK_FORMAT_R16G16B16A16_SFLOAT,
            r32_uint = VK_FORMAT_R32_UINT,
            r32_sint = VK_FORMAT_R32_SINT,
            r32_sfloat = VK_FORMAT_R32_SFLOAT,
            rg32_uint = VK_FORMAT_R32G32_UINT,
            rg32_sint = VK_FORMAT_R32G32_SINT,
            rg32_sfloat = VK_FORMAT_R32G32_SFLOAT,
            rgb32_uint = VK_FORMAT_R32G32B32_UINT,
            rgb32_sint = VK_FORMAT_R32G32B32_SINT,
            rgb32_sfloat =
              VK_FORMAT_R32G32B32_SFLOAT, // Example from prompt:
                                          // VK_FORMAT_R32G32B32_SFLOAT
            rgba_uint = VK_FORMAT_R32G32B32A32_UINT,
            rgba_sint = VK_FORMAT_R32G32B32A32_SINT,
            rgba_sfloat = VK_FORMAT_R32G32B32A32_SFLOAT,
            r64_uint = VK_FORMAT_R64_UINT,
            r64_sint = VK_FORMAT_R64_SINT,
            r64_sfloat = VK_FORMAT_R64_SFLOAT,
            rg64_uint = VK_FORMAT_R64G64_UINT,
            rg64_sint = VK_FORMAT_R64G64_SINT,
            rg64_sfloat = VK_FORMAT_R64G64_SFLOAT,
            rgb64_uint = VK_FORMAT_R64G64B64_UINT,
            rgb64_sint = VK_FORMAT_R64G64B64_SINT,
            rgb64_sfloat = VK_FORMAT_R64G64B64_SFLOAT,
            rgba64_uint = VK_FORMAT_R64G64B64A64_UINT,
            rgba64_sint = VK_FORMAT_R64G64B64A64_SINT,
            r64g64b64a64_sfloat = VK_FORMAT_R64G64B64A64_SFLOAT,
            b10g11r11_ufloat_pack32 = VK_FORMAT_B10G11R11_UFLOAT_PACK32,
            e5b9g9r9_ufloat_pack32 = VK_FORMAT_E5B9G9R9_UFLOAT_PACK32,

            // Depth/Stencil Formats
            d16_unorm = VK_FORMAT_D16_UNORM,
            x8_d24_unorm_pack32 = VK_FORMAT_X8_D24_UNORM_PACK32,
            d32_sfloat = VK_FORMAT_D32_SFLOAT,
            s8_uint = VK_FORMAT_S8_UINT,
            d16_unorm_s8_uint = VK_FORMAT_D16_UNORM_S8_UINT,
            d24_unorm_s8_uint = VK_FORMAT_D24_UNORM_S8_UINT,
            d32_sfloat_s8_uint = VK_FORMAT_D32_SFLOAT_S8_UINT,

            // Compressed Formats (BC)
            bc1_rgb_unorm_block = VK_FORMAT_BC1_RGB_UNORM_BLOCK,
            bc1_rgb_srgb_block = VK_FORMAT_BC1_RGB_SRGB_BLOCK,
            bc1_rgba_unorm_block = VK_FORMAT_BC1_RGBA_UNORM_BLOCK,
            bc1_rgba_srgb_block = VK_FORMAT_BC1_RGBA_SRGB_BLOCK,
            bc2_unorm_block = VK_FORMAT_BC2_UNORM_BLOCK,
            bc2_srgb_block = VK_FORMAT_BC2_SRGB_BLOCK,
            bc3_unorm_block = VK_FORMAT_BC3_UNORM_BLOCK,
            bc3_srgb_block = VK_FORMAT_BC3_SRGB_BLOCK,
            bc4_unorm_block = VK_FORMAT_BC4_UNORM_BLOCK,
            bc4_snorm_block = VK_FORMAT_BC4_SNORM_BLOCK,
            bc5_unorm_block = VK_FORMAT_BC5_UNORM_BLOCK,
            bc5_snorm_block = VK_FORMAT_BC5_SNORM_BLOCK,
            bc6h_ufloat_block = VK_FORMAT_BC6H_UFLOAT_BLOCK,
            bc6h_sfloat_block = VK_FORMAT_BC6H_SFLOAT_BLOCK,
            bc7_unorm_block = VK_FORMAT_BC7_UNORM_BLOCK,
            bc7_srgb_block = VK_FORMAT_BC7_SRGB_BLOCK,

            // Compressed Formats (ETC2/EAC)
            etc2_r8g8b8_unorm_block = VK_FORMAT_ETC2_R8G8B8_UNORM_BLOCK,
            etc2_r8g8b8_srgb_block = VK_FORMAT_ETC2_R8G8B8_SRGB_BLOCK,
            etc2_r8g8b8a1_unorm_block = VK_FORMAT_ETC2_R8G8B8A1_UNORM_BLOCK,
            etc2_r8g8b8a1_srgb_block = VK_FORMAT_ETC2_R8G8B8A1_SRGB_BLOCK,
            etc2_r8g8b8a8_unorm_block = VK_FORMAT_ETC2_R8G8B8A8_UNORM_BLOCK,
            etc2_r8g8b8a8_srgb_block = VK_FORMAT_ETC2_R8G8B8A8_SRGB_BLOCK,
            eac_r11_unorm_block = VK_FORMAT_EAC_R11_UNORM_BLOCK,
            eac_r11_snorm_block = VK_FORMAT_EAC_R11_SNORM_BLOCK,
            eac_r11g11_unorm_block = VK_FORMAT_EAC_R11G11_UNORM_BLOCK,
            eac_r11g11_snorm_block = VK_FORMAT_EAC_R11G11_SNORM_BLOCK,

            // Compressed Formats (ASTC)
            astc_4x4_unorm_block = VK_FORMAT_ASTC_4x4_UNORM_BLOCK,
            astc_4x4_srgb_block = VK_FORMAT_ASTC_4x4_SRGB_BLOCK,
            astc_5x4_unorm_block = VK_FORMAT_ASTC_5x4_UNORM_BLOCK,
            astc_5x4_srgb_block = VK_FORMAT_ASTC_5x4_SRGB_BLOCK,
            astc_5x5_unorm_block = VK_FORMAT_ASTC_5x5_UNORM_BLOCK,
            astc_5x5_srgb_block = VK_FORMAT_ASTC_5x5_SRGB_BLOCK,
            astc_6x5_unorm_block = VK_FORMAT_ASTC_6x5_UNORM_BLOCK,
            astc_6x5_srgb_block = VK_FORMAT_ASTC_6x5_SRGB_BLOCK,
            astc_6x6_unorm_block = VK_FORMAT_ASTC_6x6_UNORM_BLOCK,
            astc_6x6_srgb_block = VK_FORMAT_ASTC_6x6_SRGB_BLOCK,
            astc_8x5_unorm_block = VK_FORMAT_ASTC_8x5_UNORM_BLOCK,
            astc_8x5_srgb_block = VK_FORMAT_ASTC_8x5_SRGB_BLOCK,
            astc_8x6_unorm_block = VK_FORMAT_ASTC_8x6_UNORM_BLOCK,
            astc_8x6_srgb_block = VK_FORMAT_ASTC_8x6_SRGB_BLOCK,
            astc_8x8_unorm_block = VK_FORMAT_ASTC_8x8_UNORM_BLOCK,
            astc_8x8_srgb_block = VK_FORMAT_ASTC_8x8_SRGB_BLOCK,
            astc_10x5_unorm_block = VK_FORMAT_ASTC_10x5_UNORM_BLOCK,
            astc_10x5_srgb_block = VK_FORMAT_ASTC_10x5_SRGB_BLOCK,
            astc_10x6_unorm_block = VK_FORMAT_ASTC_10x6_UNORM_BLOCK,
            astc_10x6_srgb_block = VK_FORMAT_ASTC_10x6_SRGB_BLOCK,
            astc_10x8_unorm_block = VK_FORMAT_ASTC_10x8_UNORM_BLOCK,
            astc_10x8_srgb_block = VK_FORMAT_ASTC_10x8_SRGB_BLOCK,
            astc_10x10_unorm_block = VK_FORMAT_ASTC_10x10_UNORM_BLOCK,
            astc_10x10_srgb_block = VK_FORMAT_ASTC_10x10_SRGB_BLOCK,
            astc_12x10_unorm_block = VK_FORMAT_ASTC_12x10_UNORM_BLOCK,
            astc_12x10_srgb_block = VK_FORMAT_ASTC_12x10_SRGB_BLOCK,
            astc_12x12_unorm_block = VK_FORMAT_ASTC_12x12_UNORM_BLOCK,
            astc_12x12_srgb_block = VK_FORMAT_ASTC_12x12_SRGB_BLOCK,

            // YCbCr Formats (KHR Extension, now Core in 1.1)
            g8b8g8r8_422_unorm = VK_FORMAT_G8B8G8R8_422_UNORM,
            b8g8r8g8_422_unorm = VK_FORMAT_B8G8R8G8_422_UNORM,
            g8_b8_r8_3plane_420_unorm = VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM,
            g8_b8r8_2plane_420_unorm = VK_FORMAT_G8_B8R8_2PLANE_420_UNORM,
            g8_b8_r8_3plane_422_unorm = VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM,
            g8_b8r8_2plane_422_unorm = VK_FORMAT_G8_B8R8_2PLANE_422_UNORM,
            g8_b8_r8_3plane_444_unorm = VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM,
            r10x6_unorm_pack16 = VK_FORMAT_R10X6_UNORM_PACK16,
            r10x6g10x6_unorm_2pack16 = VK_FORMAT_R10X6G10X6_UNORM_2PACK16,
            r10x6g10x6b10x6a10x6_unorm_4pack16 =
              VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16,
            g10x6b10x6g10x6r10x6_422_unorm_4pack16 =
              VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16,
            b10x6g10x6r10x6g10x6_422_unorm_4pack16 =
              VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16,
            g10x6_b10x6_r10x6_3plane_420_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16,
            g10x6_b10x6r10x6_2plane_420_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16,
            g10x6_b10x6_r10x6_3plane_422_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16,
            g10x6_b10x6r10x6_2plane_422_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16,
            g10x6_b10x6_r10x6_3plane_444_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16,
            r12x4_unorm_pack16 = VK_FORMAT_R12X4_UNORM_PACK16,
            r12x4g12x4_unorm_2pack16 = VK_FORMAT_R12X4G12X4_UNORM_2PACK16,
            r12x4g12x4b12x4a12x4_unorm_4pack16 =
              VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16,
            g12x4b12x4g12x4r12x4_422_unorm_4pack16 =
              VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16,
            b12x4g12x4r12x4g12x4_422_unorm_4pack16 =
              VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16,
            g12x4_b12x4_r12x4_3plane_420_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16,
            g12x4_b12x4r12x4_2plane_420_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16,
            g12x4_b12x4_r12x4_3plane_422_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16,
            g12x4_b12x4r12x4_2plane_422_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16,
            g12x4_b12x4_r12x4_3plane_444_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16,
            g16b16g16r16_422_unorm = VK_FORMAT_G16B16G16R16_422_UNORM,
            b16g16r16g16_422_unorm = VK_FORMAT_B16G16R16G16_422_UNORM,
            g16_b16_r16_3plane_420_unorm =
              VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM,
            g16_b16r16_2plane_420_unorm = VK_FORMAT_G16_B16R16_2PLANE_420_UNORM,
            g16_b16_r16_3plane_422_unorm =
              VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM,
            g16_b16r16_2plane_422_unorm = VK_FORMAT_G16_B16R16_2PLANE_422_UNORM,
            g16_b16_r16_3plane_444_unorm =
              VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM,

            // EXT/Vendor YCbCr Formats
            g8_b8r8_2plane_444_unorm = VK_FORMAT_G8_B8R8_2PLANE_444_UNORM,
            g10x6_b10x6r10x6_2plane_444_unorm_3pack16 =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16,
            g12x4_b12x4r12x4_2plane_444_unorm_3pack16 =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16,
            g16_b16r16_2plane_444_unorm = VK_FORMAT_G16_B16R16_2PLANE_444_UNORM,

            // EXT Packed Formats
            a4r4g4b4_unorm_pack16 = VK_FORMAT_A4R4G4B4_UNORM_PACK16,
            a4b4g4r4_unorm_pack16 = VK_FORMAT_A4B4G4R4_UNORM_PACK16,

            // ASTC SFLOAT Formats
            astc_4x4_sfloat_block = VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK,
            astc_5x4_sfloat_block = VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK,
            astc_5x5_sfloat_block = VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK,
            astc_6x5_sfloat_block = VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK,
            astc_6x6_sfloat_block = VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK,
            astc_8x5_sfloat_block = VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK,
            astc_8x6_sfloat_block = VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK,
            astc_8x8_sfloat_block = VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK,
            astc_10x5_sfloat_block = VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK,
            astc_10x6_sfloat_block = VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK,
            astc_10x8_sfloat_block = VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK,
            astc_10x10_sfloat_block = VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK,
            astc_12x10_sfloat_block = VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK,
            astc_12x12_sfloat_block = VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK,

            // PVRTC Formats (IMG Vendor)
            pvrtc1_2bpp_unorm_block_img = VK_FORMAT_PVRTC1_2BPP_UNORM_BLOCK_IMG,
            pvrtc1_4bpp_unorm_block_img = VK_FORMAT_PVRTC1_4BPP_UNORM_BLOCK_IMG,
            pvrtc2_2bpp_unorm_block_img = VK_FORMAT_PVRTC2_2BPP_UNORM_BLOCK_IMG,
            pvrtc2_4bpp_unorm_block_img = VK_FORMAT_PVRTC2_4BPP_UNORM_BLOCK_IMG,
            pvrtc1_2bpp_srgb_block_img = VK_FORMAT_PVRTC1_2BPP_SRGB_BLOCK_IMG,
            pvrtc1_4bpp_srgb_block_img = VK_FORMAT_PVRTC1_4BPP_SRGB_BLOCK_IMG,
            pvrtc2_2bpp_srgb_block_img = VK_FORMAT_PVRTC2_2BPP_SRGB_BLOCK_IMG,
            pvrtc2_4bpp_srgb_block_img = VK_FORMAT_PVRTC2_4BPP_SRGB_BLOCK_IMG,

            // Vendor Specific (NV)
            // r16g16_sfixed5_nv = VK_FORMAT_R16G16_SFIXED5_NV,

            // KHR/EXT Aliases (A1B5G5R5, A8)
            a1b5g5r5_unorm_pack16_khr = VK_FORMAT_A1B5G5R5_UNORM_PACK16_KHR,
            a8_unorm_khr = VK_FORMAT_A8_UNORM_KHR,

            // Aliases to Core Formats
            // ASTC SFLOAT EXT Aliases
            astc_4x4_sfloat_block_ext = VK_FORMAT_ASTC_4x4_SFLOAT_BLOCK_EXT,
            astc_5x4_sfloat_block_ext = VK_FORMAT_ASTC_5x4_SFLOAT_BLOCK_EXT,
            astc_5x5_sfloat_block_ext = VK_FORMAT_ASTC_5x5_SFLOAT_BLOCK_EXT,
            astc_6x5_sfloat_block_ext = VK_FORMAT_ASTC_6x5_SFLOAT_BLOCK_EXT,
            astc_6x6_sfloat_block_ext = VK_FORMAT_ASTC_6x6_SFLOAT_BLOCK_EXT,
            astc_8x5_sfloat_block_ext = VK_FORMAT_ASTC_8x5_SFLOAT_BLOCK_EXT,
            astc_8x6_sfloat_block_ext = VK_FORMAT_ASTC_8x6_SFLOAT_BLOCK_EXT,
            astc_8x8_sfloat_block_ext = VK_FORMAT_ASTC_8x8_SFLOAT_BLOCK_EXT,
            astc_10x5_sfloat_block_ext = VK_FORMAT_ASTC_10x5_SFLOAT_BLOCK_EXT,
            astc_10x6_sfloat_block_ext = VK_FORMAT_ASTC_10x6_SFLOAT_BLOCK_EXT,
            astc_10x8_sfloat_block_ext = VK_FORMAT_ASTC_10x8_SFLOAT_BLOCK_EXT,
            astc_10x10_sfloat_block_ext = VK_FORMAT_ASTC_10x10_SFLOAT_BLOCK_EXT,
            astc_12x10_sfloat_block_ext = VK_FORMAT_ASTC_12x10_SFLOAT_BLOCK_EXT,
            astc_12x12_sfloat_block_ext = VK_FORMAT_ASTC_12x12_SFLOAT_BLOCK_EXT,

            // YCbCr KHR Aliases
            g8b8g8r8_422_unorm_khr = VK_FORMAT_G8B8G8R8_422_UNORM_KHR,
            b8g8r8g8_422_unorm_khr = VK_FORMAT_B8G8R8G8_422_UNORM_KHR,
            g8_b8_r8_3plane_420_unorm_khr =
              VK_FORMAT_G8_B8_R8_3PLANE_420_UNORM_KHR,
            g8_b8r8_2plane_420_unorm_khr =
              VK_FORMAT_G8_B8R8_2PLANE_420_UNORM_KHR,
            g8_b8_r8_3plane_422_unorm_khr =
              VK_FORMAT_G8_B8_R8_3PLANE_422_UNORM_KHR,
            g8_b8r8_2plane_422_unorm_khr =
              VK_FORMAT_G8_B8R8_2PLANE_422_UNORM_KHR,
            g8_b8_r8_3plane_444_unorm_khr =
              VK_FORMAT_G8_B8_R8_3PLANE_444_UNORM_KHR,
            r10x6_unorm_pack16_khr = VK_FORMAT_R10X6_UNORM_PACK16_KHR,
            r10x6g10x6_unorm_2pack16_khr =
              VK_FORMAT_R10X6G10X6_UNORM_2PACK16_KHR,
            r10x6g10x6b10x6a10x6_unorm_4pack16_khr =
              VK_FORMAT_R10X6G10X6B10X6A10X6_UNORM_4PACK16_KHR,
            g10x6b10x6g10x6r10x6_422_unorm_4pack16_khr =
              VK_FORMAT_G10X6B10X6G10X6R10X6_422_UNORM_4PACK16_KHR,
            b10x6g10x6r10x6g10x6_422_unorm_4pack16_khr =
              VK_FORMAT_B10X6G10X6R10X6G10X6_422_UNORM_4PACK16_KHR,
            g10x6_b10x6_r10x6_3plane_420_unorm_3pack16_khr =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_420_UNORM_3PACK16_KHR,
            g10x6_b10x6r10x6_2plane_420_unorm_3pack16_khr =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_420_UNORM_3PACK16_KHR,
            g10x6_b10x6_r10x6_3plane_422_unorm_3pack16_khr =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_422_UNORM_3PACK16_KHR,
            g10x6_b10x6r10x6_2plane_422_unorm_3pack16_khr =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_422_UNORM_3PACK16_KHR,
            g10x6_b10x6_r10x6_3plane_444_unorm_3pack16_khr =
              VK_FORMAT_G10X6_B10X6_R10X6_3PLANE_444_UNORM_3PACK16_KHR,
            r12x4_unorm_pack16_khr = VK_FORMAT_R12X4_UNORM_PACK16_KHR,
            r12x4g12x4_unorm_2pack16_khr =
              VK_FORMAT_R12X4G12X4_UNORM_2PACK16_KHR,
            r12x4g12x4b12x4a12x4_unorm_4pack16_khr =
              VK_FORMAT_R12X4G12X4B12X4A12X4_UNORM_4PACK16_KHR,
            g12x4b12x4g12x4r12x4_422_unorm_4pack16_khr =
              VK_FORMAT_G12X4B12X4G12X4R12X4_422_UNORM_4PACK16_KHR,
            b12x4g12x4r12x4g12x4_422_unorm_4pack16_khr =
              VK_FORMAT_B12X4G12X4R12X4G12X4_422_UNORM_4PACK16_KHR,
            g12x4_b12x4_r12x4_3plane_420_unorm_3pack16_khr =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_420_UNORM_3PACK16_KHR,
            g12x4_b12x4r12x4_2plane_420_unorm_3pack16_khr =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_420_UNORM_3PACK16_KHR,
            g12x4_b12x4_r12x4_3plane_422_unorm_3pack16_khr =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_422_UNORM_3PACK16_KHR,
            g12x4_b12x4r12x4_2plane_422_unorm_3pack16_khr =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_422_UNORM_3PACK16_KHR,
            g12x4_b12x4_r12x4_3plane_444_unorm_3pack16_khr =
              VK_FORMAT_G12X4_B12X4_R12X4_3PLANE_444_UNORM_3PACK16_KHR,
            g16b16g16r16_422_unorm_khr = VK_FORMAT_G16B16G16R16_422_UNORM_KHR,
            b16g16r16g16_422_unorm_khr = VK_FORMAT_B16G16R16G16_422_UNORM_KHR,
            g16_b16_r16_3plane_420_unorm_khr =
              VK_FORMAT_G16_B16_R16_3PLANE_420_UNORM_KHR,
            g16_b16r16_2plane_420_unorm_khr =
              VK_FORMAT_G16_B16R16_2PLANE_420_UNORM_KHR,
            g16_b16_r16_3plane_422_unorm_khr =
              VK_FORMAT_G16_B16_R16_3PLANE_422_UNORM_KHR,
            g16_b16r16_2plane_422_unorm_khr =
              VK_FORMAT_G16_B16R16_2PLANE_422_UNORM_KHR,
            g16_b16_r16_3plane_444_unorm_khr =
              VK_FORMAT_G16_B16_R16_3PLANE_444_UNORM_KHR,

            // YCbCr EXT Aliases
            g8_b8r8_2plane_444_unorm_ext =
              VK_FORMAT_G8_B8R8_2PLANE_444_UNORM_EXT,
            g10x6_b10x6r10x6_2plane_444_unorm_3pack16_ext =
              VK_FORMAT_G10X6_B10X6R10X6_2PLANE_444_UNORM_3PACK16_EXT,
            g12x4_b12x4r12x4_2plane_444_unorm_3pack16_ext =
              VK_FORMAT_G12X4_B12X4R12X4_2PLANE_444_UNORM_3PACK16_EXT,
            g16_b16r16_2plane_444_unorm_ext =
              VK_FORMAT_G16_B16R16_2PLANE_444_UNORM_EXT,

            // A4 Packed EXT Aliases
            a4r4g4b4_unorm_pack16_ext = VK_FORMAT_A4R4G4B4_UNORM_PACK16_EXT,
            a4b4g4r4_unorm_pack16_ext = VK_FORMAT_A4B4G4R4_UNORM_PACK16_EXT,

            // NV Alias
            r16g16_s10_5_nv = VK_FORMAT_R16G16_S10_5_NV,

            // Max Enum
            max_enum_format = VK_FORMAT_MAX_ENUM
        };

        enum class image_aspect_flags : uint32_t {
            color_bit = VK_IMAGE_ASPECT_COLOR_BIT,
            depth_bit = VK_IMAGE_ASPECT_DEPTH_BIT,
            stencil_bit = VK_IMAGE_ASPECT_STENCIL_BIT,
            metadata_bit = VK_IMAGE_ASPECT_METADATA_BIT,
            plane0_bit = VK_IMAGE_ASPECT_PLANE_0_BIT,
            plane1_bit = VK_IMAGE_ASPECT_PLANE_1_BIT,
            plane2_bit = VK_IMAGE_ASPECT_PLANE_2_BIT,
            none = VK_IMAGE_ASPECT_NONE,
            memory_plane0_bit_ext = VK_IMAGE_ASPECT_MEMORY_PLANE_0_BIT_EXT,
            memory_plane1_bit_ext = VK_IMAGE_ASPECT_MEMORY_PLANE_1_BIT_EXT,
            memory_plane2_bit_ext = VK_IMAGE_ASPECT_MEMORY_PLANE_2_BIT_EXT,
            plane1_bit_khr = VK_IMAGE_ASPECT_PLANE_1_BIT_KHR,
            plane2_bit_khr = VK_IMAGE_ASPECT_PLANE_2_BIT_KHR,
            none_khr = VK_IMAGE_ASPECT_NONE_KHR,
            bits_max_enum = VK_IMAGE_ASPECT_FLAG_BITS_MAX_ENUM
        };

        enum class object_type : uint64_t {
            unknown = VK_OBJECT_TYPE_UNKNOWN,
            instance = VK_OBJECT_TYPE_INSTANCE,
            physical_device = VK_OBJECT_TYPE_PHYSICAL_DEVICE,
            device = VK_OBJECT_TYPE_DEVICE,
            queue = VK_OBJECT_TYPE_QUEUE,
            semaphore = VK_OBJECT_TYPE_SEMAPHORE,
            command_buffer = VK_OBJECT_TYPE_COMMAND_BUFFER,
            fence = VK_OBJECT_TYPE_FENCE,
            device_memory = VK_OBJECT_TYPE_DEVICE_MEMORY,
            buffer = VK_OBJECT_TYPE_BUFFER,
            image = VK_OBJECT_TYPE_IMAGE,
            event = VK_OBJECT_TYPE_EVENT,
            query_pool = VK_OBJECT_TYPE_QUERY_POOL,
            buffer_view = VK_OBJECT_TYPE_BUFFER_VIEW,
            image_view = VK_OBJECT_TYPE_IMAGE_VIEW,
            shader_module = VK_OBJECT_TYPE_SHADER_MODULE,
            pipeline_cache = VK_OBJECT_TYPE_PIPELINE_CACHE,
            pipeline_layout = VK_OBJECT_TYPE_PIPELINE_LAYOUT,
            render_pass = VK_OBJECT_TYPE_RENDER_PASS,
            pipeline = VK_OBJECT_TYPE_PIPELINE,
            descriptor_set_layout = VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT,
            sampler = VK_OBJECT_TYPE_SAMPLER,
            descriptor_pool = VK_OBJECT_TYPE_DESCRIPTOR_POOL,
            descriptor_set = VK_OBJECT_TYPE_DESCRIPTOR_SET,
            framebuffer = VK_OBJECT_TYPE_FRAMEBUFFER,
            command_pool = VK_OBJECT_TYPE_COMMAND_POOL,
            descriptor_update_template =
              VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE,
            sampler_ycbcr_conversion = VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION,
            private_data_slot = VK_OBJECT_TYPE_PRIVATE_DATA_SLOT,
            surface_khr = VK_OBJECT_TYPE_SURFACE_KHR,
            swapchain_khr = VK_OBJECT_TYPE_SWAPCHAIN_KHR,
            display_khr = VK_OBJECT_TYPE_DISPLAY_KHR,
            display_mode_khr = VK_OBJECT_TYPE_DISPLAY_MODE_KHR,
            debug_report_callback_ext =
              VK_OBJECT_TYPE_DEBUG_REPORT_CALLBACK_EXT,
            video_session_khr = VK_OBJECT_TYPE_VIDEO_SESSION_KHR,
            video_session_parameters_khr =
              VK_OBJECT_TYPE_VIDEO_SESSION_PARAMETERS_KHR,
            cu_module_nvx = VK_OBJECT_TYPE_CU_MODULE_NVX,
            cu_function_nvx = VK_OBJECT_TYPE_CU_FUNCTION_NVX,
            debug_utils_messenger_ext =
              VK_OBJECT_TYPE_DEBUG_UTILS_MESSENGER_EXT,
            // gpa_session_amd = VK_OBJECT_TYPE_GPA_SESSION_AMD,
            acceleration_structure_khr =
              VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_KHR,
            validation_cache_ext = VK_OBJECT_TYPE_VALIDATION_CACHE_EXT,
            acceleration_structure_nv =
              VK_OBJECT_TYPE_ACCELERATION_STRUCTURE_NV,
            performance_configuration_intel =
              VK_OBJECT_TYPE_PERFORMANCE_CONFIGURATION_INTEL,
            deferred_operation_khr = VK_OBJECT_TYPE_DEFERRED_OPERATION_KHR,
            indirect_commands_layout_nv =
              VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_NV,
#ifdef VK_ENABLE_BETA_EXTENSIONS
            cuda_module_nv = VK_OBJECT_TYPE_CUDA_MODULE_NV,
#endif
#ifdef VK_ENABLE_BETA_EXTENSIONS
            cuda_function_nv = VK_OBJECT_TYPE_CUDA_FUNCTION_NV,
#endif
            buffer_collection_fuchsia =
              VK_OBJECT_TYPE_BUFFER_COLLECTION_FUCHSIA,
            micromap_ext = VK_OBJECT_TYPE_MICROMAP_EXT,
            // tensor_arm = VK_OBJECT_TYPE_TENSOR_ARM,
            // tensor_view_arm = VK_OBJECT_TYPE_TENSOR_VIEW_ARM,
            optical_flow_session_nv = VK_OBJECT_TYPE_OPTICAL_FLOW_SESSION_NV,
            shader_ext = VK_OBJECT_TYPE_SHADER_EXT,
            pipeline_binary_khr = VK_OBJECT_TYPE_PIPELINE_BINARY_KHR,
            // data_graph_pipeline_session_arm =
            //   VK_OBJECT_TYPE_DATA_GRAPH_PIPELINE_SESSION_ARM,
            // external_compute_queue_nv =
            //   VK_OBJECT_TYPE_EXTERNAL_COMPUTE_QUEUE_NV,
            indirect_commands_layout_ext =
              VK_OBJECT_TYPE_INDIRECT_COMMANDS_LAYOUT_EXT,
            indirect_execution_set_ext =
              VK_OBJECT_TYPE_INDIRECT_EXECUTION_SET_EXT,
            // shader_instrumentation_arm =
            //   VK_OBJECT_TYPE_SHADER_INSTRUMENTATION_ARM,
            descriptor_update_template_khr =
              VK_OBJECT_TYPE_DESCRIPTOR_UPDATE_TEMPLATE_KHR,
            sampler_ycbcr_conversion_khr =
              VK_OBJECT_TYPE_SAMPLER_YCBCR_CONVERSION_KHR,
            private_data_slot_ext = VK_OBJECT_TYPE_PRIVATE_DATA_SLOT_EXT,
        };

        /**
         * @brief message sevierity explicitly to max size of a byte
         */
        enum message : uint32_t {
            verbose = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT,
            info = VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT,
            warning = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT,
            error = VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
            max_num = VK_DEBUG_UTILS_MESSAGE_SEVERITY_FLAG_BITS_MAX_ENUM_EXT
        };

        enum debug : uint32_t {
            general = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT,
            validation = VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT,
            performance = VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
            device_address_binding_ext =
              VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT,
            max_enum = VK_DEBUG_UTILS_MESSAGE_TYPE_FLAG_BITS_MAX_ENUM_EXT
        };

        enum class api_version : uint32_t {
            vk_1_2 = VK_MAKE_API_VERSION(0, 1, 2, 0), // vulkan version 1.2
            vk_1_3 = VK_MAKE_API_VERSION(0, 1, 3, 0), // vulkan version 1.3
            vk_1_4 = VK_MAKE_API_VERSION(0, 1, 4, 0), // vulkan version 1.4
        };

        struct debug_message_utility {
            uint32_t severity;
            uint32_t message_type;
            uint32_t (*callback)(VkDebugUtilsMessageSeverityFlagBitsEXT,
                                 VkDebugUtilsMessageTypeFlagsEXT,
                                 const VkDebugUtilsMessengerCallbackDataEXT*,
                                 void*) = nullptr;
        };

        struct debug_label {
            std::string name;
            std::array<float, 4> color;
        };

        struct debug_object_name {
            object_type object_type;
            uint64_t object_handle;
            std::string_view name;
        };

        struct debug_messenger_callback_data {
            std::string_view name;
            int32_t message_id;
            std::string_view message;
            std::span<const debug_label> queue_labels = {};
            std::span<const debug_label> cmd_buf_labels = {};
            std::span<const debug_object_name> objects = {};
        };

        struct application_params {
            std::string name = "";
            api_version version;
            std::span<const char*> validations;
            std::span<const char*> extensions;
        };

        struct filter_range {
            VkFilter min;
            VkFilter max;
        };

        struct layer_properties {
            std::string name;
            uint32_t version;
            uint32_t impl_version;
            std::string description;
        };

        struct allocation_params {
            // uint32_t size=0;
            uint32_t memory_supported_mask = 0;
            // uint32_t memory_index=0;
        };

        //! @brief Defines the enum types for a selection of gpu device
        // types to select according to your hardware specs

        /**
         * @brief Defines the enum types for a selection of gpu device
         * types to select according to your hardware specs
         *
         * @param other      - device does not match any other available types
         * @param integrated - the device is typically embedded in or tightly
         * coupled with the host.
         * @param discrete   - the device is typically a separate processor
         * connected to the host via an interlink.
         * @param virtual    - the device is typically a virtual node in a
         * virtualization environment.
         * @param type_cpu   - the device is typically running on the same
         * processor as the host
         */
        enum class physical_gpu : uint8_t {
            other = VK_PHYSICAL_DEVICE_TYPE_OTHER,
            integrated = VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU,
            discrete = VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU,
            virtualized = VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU,
            type_cpu = VK_PHYSICAL_DEVICE_TYPE_CPU,
        };

        /**
         * @brief Enumeration represents configuration for the physical device
         *
         * Defines the configuration for the VkPhysicalDevice handler to be
         * created with
         */
        struct physical_enumeration {
            physical_gpu device_type;
        };

        struct surface_params {
            VkSurfaceCapabilitiesKHR capabilities;
            VkSurfaceFormatKHR format;
            uint32_t image_size = 0; // requested surface image size
        };

        struct queue_params {
            uint32_t family = -1;
            uint32_t index = -1;
        };

        struct queue_indices {
            uint32_t graphics = -1;
            uint32_t compute = -1;
            uint32_t transfer = -1;
        };

        struct device_params {
            void* features{};
            std::span<float> queue_priorities{};
            std::span<const char*>
              extensions{}; // Can add VK_KHR_SWAPCHAIN_EXTENSION_NAME to this
                            // extension
            uint32_t queue_family_index = 0;
        };

        /**
         * @param renderpass vulkan requires framebuffers to know renderpasses
         * up front
         * @param views framebuffers provide the actual image views that will
         * serve as attachments to the renderpass handle
         * @param extent are for framebuffers to pass in frame image views to
         * the screen. Should be the size of the window viewport specified
         */
        struct framebuffer_params {
            VkRenderPass renderpass = nullptr;
            std::span<VkImageView> views;
            VkExtent2D extent{};
        };

        /**
         * @param Primary
         * submission: immediately to vulkan queue for executing on device
         * execution: vkQueueSubmit primarily submits primary command buffers
         *
         * @param Seconary
         * submission: Cannot be submitted directly to vulkan queue
         * execution: Indirect execution by being called from primary command
         * buffers using `vkCmdExecuteCommands`
         *
         * When executed within render-pass instance, they inherit
         * renderpass/subpass state from primary command buffer
         *
         * Can be allocated and recorded in parallel, which can leverage
         * devices that support multi-core processing
         *
         * Have independent lifetimes that can be managed independently of
         * primary command buffers, allowing for more flexible resource
         * management
         */
        enum class command_levels : uint32_t {
            primary = 0,
            secondary = 1,
            max_enum = VK_COMMAND_BUFFER_LEVEL_MAX_ENUM,
        };

        /**
         * @param transient represents VK_COMMAND_POOL_CREATE_TRANSIENT_BIT
         *
         * Usage: specifies command buffers allocated from pool are short-lived,
         * meaning they will reset or be freed in a short time-frame. Flag may
         * also be used by implementation to control memory allocation behavior
         * within the pool
         *
         * @param reset represents
         * VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT
         *
         * Usage: Allows command buffers allocated from the pool to be
         * individually reset to their initial state; either by calling
         * vkResetCommandBuffer or implicit reset when calling
         * vkBeginCommandBuffer
         *
         * @param protected_bit represents VK_COMMAND_POOL_CREATE_PROTECTED_BIT
         *
         * Usage: Specifies command buffers allocated from pool are protected
         * command buffers; meaning the the memory allocated with the command
         * pool is protected
         *
         *
         */
        enum command_pool_flags : uint32_t {
            transient =
              VK_COMMAND_POOL_CREATE_TRANSIENT_BIT, // represents
                                                    // VK_COMMAND_POOL_CREATE_TRANSIENT_BIT
            reset =
              VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, // represents
                                                               // VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT
            protected_bit =
              VK_COMMAND_POOL_CREATE_PROTECTED_BIT, // represents
                                                    // VK_COMMAND_POOL_CREATE_PROTECTED_BIT
            max_enum_bit =
              VK_COMMAND_POOL_CREATE_FLAG_BITS_MAX_ENUM, // represents
                                                         // VK_COMMAND_POOL_CREATE_FLAG_BITS_MAX_ENUM
        };

        enum class present_mode : uint32_t {
            immediate = VK_PRESENT_MODE_IMMEDIATE_KHR,
            mailbox_khr = VK_PRESENT_MODE_MAILBOX_KHR,
            fifo_khr = VK_PRESENT_MODE_FIFO_KHR,
            fifo_relaxed_khr = VK_PRESENT_MODE_FIFO_RELAXED_KHR,
            shared_demand_refresh_khr =
              VK_PRESENT_MODE_SHARED_DEMAND_REFRESH_KHR,
            shared_continuous_refresh_khr =
              VK_PRESENT_MODE_SHARED_CONTINUOUS_REFRESH_KHR
        };

        struct swapchain_params {
            uint32_t width;
            uint32_t height;
            uint32_t present_index = -1;

            uint64_t depth; // depth format
            present_mode present_mode = present_mode::fifo_khr;
            bool clipped = true;
        };

        /**
         * @brief settings for specifying command buffers to construct
         *
         * @param Levels are for specifying the kind of command buffer being
         * constructed
         *
         * queue_index specifies the queue family associated with this
         * command buffer
         *
         * pool_flag in the context of the command buffers are used to
         * control memory allocation behavior within the command buffer pool to
         * allocate
         *
         * @param VK_COMMAND_POOL_CREATE_TRANSIENT_BIT Indicates command buffers
         * allocated from pool will be short-lived, meaning they'll reset or
         * freed quickly
         * @param VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT Allows
         * individual command buffers allocated from the pool to be reset to
         * their initial state using `vkResetCommandBuffer`
         * @param VK_COMMAND_POOL_CREATE_PROTECTED_BIT Designates command
         * buffers allocated from the pool as protective command buffers,
         * implying they are stored in protected memory and access to them is
         * restricted to authorized operations
         */
        struct command_params {
            command_levels levels;
            uint32_t queue_index = -1;
            // VkCommandPoolCreateFlagBits pool_flag;
            command_pool_flags flags;
        };

        struct renderpass_attachments {
            std::span<VkClearColorValue> clear_values{};
            std::span<VkAttachmentDescription> attachments{};
            std::span<VkSubpassDescription> subpass_descriptions{};
            std::span<VkSubpassDependency> dependencies{};
        };

        enum subpass_contents : uint32_t {
            inline_bit =
              VK_SUBPASS_CONTENTS_INLINE, // represents
                                          // VK_SUBPASS_CONTENTS_INLINE
            secondary_command =
              VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS, // represents
                                                             // VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS
            inline_and_secondary_command_khr =
              VK_SUBPASS_CONTENTS_INLINE_AND_SECONDARY_COMMAND_BUFFERS_EXT, // represents
                                                                            // VK_SUBPASS_CONTENTS_INLINE_AND_SECONDARY_COMMAND_BUFFERS_KHR
                                                                            // and
                                                                            // VK_SUBPASS_CONTENTS_INLINE_AND_SECONDARY_COMMAND_BUFFERS_EXT
            max_enum_content =
              VK_SUBPASS_CONTENTS_MAX_ENUM // represents
                                           // VK_SUBPASS_CONTENTS_MAX_ENUM
        };

        enum class image_layout : uint32_t {
            undefined = VK_IMAGE_LAYOUT_UNDEFINED, // VK_IMAGE_LAYOUT_UNDEFINED
            general = VK_IMAGE_LAYOUT_GENERAL,     // VK_IMAGE_LAYOUT_GENERAL
            color_optimal =
              VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
            depth_stencil_optimal =
              VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
            depth_stencil_read_only_optimal =
              VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL
            shader_read_only_optimal =
              VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
            transfer_src_optimal =
              VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, // VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL
            transfer_dst_optimal =
              VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, // VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
            preinitialized =
              VK_IMAGE_LAYOUT_PREINITIALIZED, // VK_IMAGE_LAYOUT_PREINITIALIZED
            depth_read_only_stencil_attachment_optimal =
              VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL
            depth_attachment_stencil_read_only_optimal =
              VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL
            depth_attachment_optimal =
              VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL
            depth_read_only_optimal =
              VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL
            stencil_attachment_optimal =
              VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL
            stencil_read_only_optimal =
              VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL
            read_only_optimal =
              VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL, // VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
            attachment_optimal =
              VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL, // VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL
            rendering_local_read =
              VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ, // VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ
            present_src_khr =
              VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, // VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
            video_decode_dst_khr =
              VK_IMAGE_LAYOUT_VIDEO_DECODE_DST_KHR, // VK_IMAGE_LAYOUT_VIDEO_DECODE_DST_KHR
            video_decode_src_khr =
              VK_IMAGE_LAYOUT_VIDEO_DECODE_SRC_KHR, // VK_IMAGE_LAYOUT_VIDEO_DECODE_SRC_KHR
            video_decode_dpb_khr =
              VK_IMAGE_LAYOUT_VIDEO_DECODE_DPB_KHR, // VK_IMAGE_LAYOUT_VIDEO_DECODE_DPB_KHR
            shared_present_khr =
              VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR, // VK_IMAGE_LAYOUT_SHARED_PRESENT_KHR
            fragment_density_map_optimal_ext =
              VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT, // VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT
            fragment_shading_rate_attachment_optimal_khr =
              VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_FRAGMENT_SHADING_RATE_ATTACHMENT_OPTIMAL_KHR
            video_encode_dst_khr =
              VK_IMAGE_LAYOUT_VIDEO_ENCODE_DST_KHR, // VK_IMAGE_LAYOUT_VIDEO_ENCODE_DST_KHR
            video_encode_src_khr =
              VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR, // VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR
            video_encode_dpb_khr =
              VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR, // VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR
            attachment_feedback_loop_optimal_ext =
              VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT, // VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT
#ifdef VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM
            tensor_aliasing_arm =
              VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM, // VK_IMAGE_LAYOUT_TENSOR_ALIASING_ARM
#endif
            video_encode_quantization_map_khr =
              VK_IMAGE_LAYOUT_VIDEO_ENCODE_QUANTIZATION_MAP_KHR, // VK_IMAGE_LAYOUT_VIDEO_ENCODE_QUANTIZATION_MAP_KHR
#ifdef VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT
            zero_initialized_ext =
              VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT, // VK_IMAGE_LAYOUT_ZERO_INITIALIZED_EXT
#endif
            depth_read_only_stencil_attachment_optimal_khr =
              VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL_KHR
            depth_attachment_stencil_read_only_optimal_khr =
              VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL_KHR
            shading_rate_optimal_nv =
              VK_IMAGE_LAYOUT_SHADING_RATE_OPTIMAL_NV, // VK_IMAGE_LAYOUT_SHADING_RATE_OPTIMAL_NV
            rendering_local_read_khr =
              VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ_KHR, // VK_IMAGE_LAYOUT_RENDERING_LOCAL_READ_KHR
            depth_attachment_optimal_khr =
              VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL_KHR
            depth_read_only_optimal_khr =
              VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL_KHR
            stencil_attachment_optimal_khr =
              VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL_KHR
            stencil_read_only_optimal_khr =
              VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL_KHR
            read_only_optimal_khr =
              VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL_KHR, // VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL_KHR
            attachment_optimal_khr =
              VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL_KHR // VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL_KHR
        };

        enum class resolved_mode_flags : uint32_t {
            none = VK_RESOLVE_MODE_NONE,
            sample_zero_bit = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT,
            average_bit = VK_RESOLVE_MODE_AVERAGE_BIT,
            min_bit = VK_RESOLVE_MODE_MIN_BIT,
            max_bit = VK_RESOLVE_MODE_MAX_BIT,
            // external_format_downsample_bit =
            //   VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_BIT_ANDROID,
            // custom_bit = VK_RESOLVE_MODE_CUSTOM_BIT_EXT,
            none_khr = VK_RESOLVE_MODE_NONE_KHR,
            sample_zero_bit_khr = VK_RESOLVE_MODE_SAMPLE_ZERO_BIT_KHR,
            average_bit_khr = VK_RESOLVE_MODE_AVERAGE_BIT_KHR,
            min_bit_khr = VK_RESOLVE_MODE_MIN_BIT_KHR,
            max_bit_khr = VK_RESOLVE_MODE_MAX_BIT_KHR,

            external_format_downsample_android =
              VK_RESOLVE_MODE_EXTERNAL_FORMAT_DOWNSAMPLE_ANDROID
        };

        enum primitive_topology : uint8_t {
            point_light = VK_PRIMITIVE_TOPOLOGY_POINT_LIST,
            line_light = VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
            line_strip = VK_PRIMITIVE_TOPOLOGY_LINE_STRIP,
            triangle_list = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            triangle_strip = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP,
            triangle_fan = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN,
            line_list_with_adjacent =
              VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY,
            line_strip_with_adjacent =
              VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY,
            triangle_list_with_adjacent =
              VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY,
            triangle_strip_with_adjacent =
              VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY,
            patch_list = VK_PRIMITIVE_TOPOLOGY_PATCH_LIST
        };

        enum polygon_mode : uint32_t {
            fill = VK_POLYGON_MODE_FILL,
            line = VK_POLYGON_MODE_LINE,
            point = VK_POLYGON_MODE_POINT,
            fill_rectangle_nv = VK_POLYGON_MODE_FILL_RECTANGLE_NV,
        };

        enum class cull_mode : uint8_t {
            none = VK_CULL_MODE_NONE,
            front_bit = VK_CULL_MODE_FRONT_BIT,
            back_bit = VK_CULL_MODE_BACK_BIT,
            front_and_back = VK_CULL_MODE_FRONT_AND_BACK,
        };

        enum class front_face : uint8_t {
            counter_clockwise = VK_FRONT_FACE_COUNTER_CLOCKWISE,
            clockwise = VK_FRONT_FACE_CLOCKWISE
        };

        enum class blend_factor : uint8_t {
            zero = VK_BLEND_FACTOR_ZERO,
            one = VK_BLEND_FACTOR_ONE,
            src_color = VK_BLEND_FACTOR_SRC_COLOR,
            one_minus_src_color = VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR,
            dst_color = VK_BLEND_FACTOR_DST_COLOR,
            one_minus_dst_color = VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR,
            src_alpha = VK_BLEND_FACTOR_SRC_ALPHA,
            one_minus_src_alpha = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
            dst_alpha = VK_BLEND_FACTOR_DST_ALPHA,
            one_minus_dst_alpha = VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA,
            constant_color = VK_BLEND_FACTOR_CONSTANT_COLOR,
            constant_alpha = VK_BLEND_FACTOR_CONSTANT_ALPHA,
            one_minus_constant_alpha = VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA,
            src_alpha_saturate = VK_BLEND_FACTOR_SRC_ALPHA_SATURATE,
            src1_color = VK_BLEND_FACTOR_SRC1_COLOR,
            one_minus_src1_color = VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR,
            src1_alpha = VK_BLEND_FACTOR_SRC1_ALPHA,
            one_minus_src1_alpha = VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA
        };

        enum class buffer_usage : uint32_t {
            transfer_src_bit = VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            transfer_dst_bit = VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            uniform_texel_buffer_bit = VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT,
            storage_texel_buffer_bit = VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT,
            uniform_buffer_bit = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            storage_buffer_bit = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,
            index_buffer_bit = VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            vertex_buffer_bit = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            indirect_buffer_bit = VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
            shader_device_address_bit =
              VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
            video_decode_src_bit_khr = VK_BUFFER_USAGE_VIDEO_DECODE_SRC_BIT_KHR,
            video_decode_dst_bit_khr = VK_BUFFER_USAGE_VIDEO_DECODE_DST_BIT_KHR,
            transform_feedback_buffer_bit_ext =
              VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT,
            transform_feedback_counter_buffer_bit_ext =
              VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_COUNTER_BUFFER_BIT_EXT,
            conditoinal_rendering_bit_ext =
              VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT,
#ifdef VK_ENABLE_BETA_EXTENSIONS
            execution_graph_scratch_bit_amdx =
              VK_BUFFER_USAGE_EXECUTION_GRAPH_SCRATCH_BIT_AMDX,
#endif

#if defined(VK_EXT_descriptor_heap)
            descriptor_heap_bit = VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT,
#endif
            acceleration_structure_build_input_read_only_bit_khr =
              VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,
            acceleration_structure_storage_bit_khr =
              VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,
            shader_binding_table_bit_khr =
              VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR,
            video_encode_dst_bit_khr = VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR,
            encode_src_bit_khr = VK_BUFFER_USAGE_VIDEO_ENCODE_SRC_BIT_KHR,
            sampler_descriptor_buffer_bit_ext =
              VK_BUFFER_USAGE_SAMPLER_DESCRIPTOR_BUFFER_BIT_EXT,
            descriptor_buffer_bit_ext =
              VK_BUFFER_USAGE_RESOURCE_DESCRIPTOR_BUFFER_BIT_EXT,
            descriptors_descriptor_buffer_bit_ext =
              VK_BUFFER_USAGE_PUSH_DESCRIPTORS_DESCRIPTOR_BUFFER_BIT_EXT,
            micromap_build_input_read_only_bit_ext =
              VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT,
            micromap_storage_bit_ext = VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT,
            // tile_memory_bit_qcom = VK_BUFFER_USAGE_TILE_MEMORY_BIT_QCOM,
            ray_tracing_bit_nv = VK_BUFFER_USAGE_RAY_TRACING_BIT_NV,
            shader_device_address_bit_ext =
              VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_EXT,
            shader_device_address_bit_khr =
              VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_KHR,
            flags_bit_max_enum = VK_BUFFER_USAGE_FLAG_BITS_MAX_ENUM
        };

        enum class blend_op : uint32_t {
            add = VK_BLEND_OP_ADD,
            subtract = VK_BLEND_OP_SUBTRACT,
            reverse_subtract = VK_BLEND_OP_REVERSE_SUBTRACT,
            min = VK_BLEND_OP_MIN,
            max = VK_BLEND_OP_MAX,
            zero_ext = VK_BLEND_OP_ZERO_EXT,
            src_ext = VK_BLEND_OP_SRC_EXT,
            dst_ext = VK_BLEND_OP_DST_EXT,
            src_over_ext = VK_BLEND_OP_SRC_OVER_EXT,
            dst_over_ext = VK_BLEND_OP_DST_OVER_EXT,
            src_in_ext = VK_BLEND_OP_SRC_IN_EXT,
            dst_in_ext = VK_BLEND_OP_DST_IN_EXT,
            src_out_ext = VK_BLEND_OP_SRC_OUT_EXT,
            dst_out_ext = VK_BLEND_OP_DST_OUT_EXT,
            src_atop_ext = VK_BLEND_OP_SRC_ATOP_EXT,
            dst_atop_ext = VK_BLEND_OP_DST_ATOP_EXT,
            xor_ext = VK_BLEND_OP_XOR_EXT,
            multiply_ext = VK_BLEND_OP_MULTIPLY_EXT,
            screen_ext = VK_BLEND_OP_SCREEN_EXT,
            overlay_ext = VK_BLEND_OP_OVERLAY_EXT,
            darken_ext = VK_BLEND_OP_DARKEN_EXT,
            lighten_ext = VK_BLEND_OP_LIGHTEN_EXT,
            colordodge_ext = VK_BLEND_OP_COLORDODGE_EXT,
            colorburn_ext = VK_BLEND_OP_COLORBURN_EXT,
            hardlight_ext = VK_BLEND_OP_HARDLIGHT_EXT,
            softlight_ext = VK_BLEND_OP_SOFTLIGHT_EXT,
            difference_ext = VK_BLEND_OP_DIFFERENCE_EXT,
            exclusion_ext = VK_BLEND_OP_EXCLUSION_EXT,
            invert_ext = VK_BLEND_OP_INVERT_EXT,
            invert_rgb_ext = VK_BLEND_OP_INVERT_RGB_EXT,
            lineardodge_ext = VK_BLEND_OP_LINEARDODGE_EXT,
            linearburn_ext = VK_BLEND_OP_LINEARBURN_EXT,
            vividlight_ext = VK_BLEND_OP_VIVIDLIGHT_EXT,
            linearlight_ext = VK_BLEND_OP_LINEARLIGHT_EXT,
            pinlight_ext = VK_BLEND_OP_PINLIGHT_EXT,
            hardmix_ext = VK_BLEND_OP_HARDMIX_EXT,
            hsl_hue_ext = VK_BLEND_OP_HSL_HUE_EXT,
            hsl_saturation_ext = VK_BLEND_OP_HSL_SATURATION_EXT,
            hsl_color_ext = VK_BLEND_OP_HSL_COLOR_EXT,
            hsl_luminosity_ext = VK_BLEND_OP_HSL_LUMINOSITY_EXT,
            plus_ext = VK_BLEND_OP_PLUS_EXT,
            plus_clamped_ext = VK_BLEND_OP_PLUS_CLAMPED_EXT,
            plus_clamped_alpha_ext = VK_BLEND_OP_PLUS_CLAMPED_ALPHA_EXT,
            plus_darker_ext = VK_BLEND_OP_PLUS_DARKER_EXT,
            minus_ext = VK_BLEND_OP_MINUS_EXT,
            minus_clamped_ext = VK_BLEND_OP_MINUS_CLAMPED_EXT,
            contrast_ext = VK_BLEND_OP_CONTRAST_EXT,
            invert_ovg_ext = VK_BLEND_OP_INVERT_OVG_EXT,
            red_ext = VK_BLEND_OP_RED_EXT,
            green_ext = VK_BLEND_OP_GREEN_EXT,
            blue_ext = VK_BLEND_OP_BLUE_EXT
        };

        // VkColorComponentFlags
        enum color_component : uint8_t {
            red = VK_COLOR_COMPONENT_R_BIT,
            green = VK_COLOR_COMPONENT_G_BIT,
            blue = VK_COLOR_COMPONENT_B_BIT,
            alpha = VK_COLOR_COMPONENT_A_BIT
        };

        enum class logical_op : uint8_t {
            clear = VK_LOGIC_OP_CLEAR,
            bit_and = VK_LOGIC_OP_AND,
            and_reverse = VK_LOGIC_OP_AND_REVERSE,
            copy = VK_LOGIC_OP_COPY,
            and_inverted = VK_LOGIC_OP_AND_INVERTED,
            no_op = VK_LOGIC_OP_NO_OP,
            bit_xor = VK_LOGIC_OP_XOR,
            bit_or = VK_LOGIC_OP_OR,
            nor = VK_LOGIC_OP_NOR,
            equivalent = VK_LOGIC_OP_EQUIVALENT,
            invert = VK_LOGIC_OP_INVERT,
            or_reverse = VK_LOGIC_OP_OR_REVERSE,
            copy_inverted = VK_LOGIC_OP_COPY_INVERTED,
            or_inverted = VK_LOGIC_OP_OR_INVERTED,
            nand = VK_LOGIC_OP_NAND,
            set = VK_LOGIC_OP_SET
        };

        enum class compare_op : uint8_t {
            never = VK_COMPARE_OP_NEVER,
            less = VK_COMPARE_OP_LESS,
            equal = VK_COMPARE_OP_EQUAL,
            less_or_equal = VK_COMPARE_OP_LESS_OR_EQUAL,
            greater = VK_COMPARE_OP_GREATER,
            not_equal = VK_COMPARE_OP_NOT_EQUAL,
            greater_or_equal = VK_COMPARE_OP_GREATER_OR_EQUAL,
            always = VK_COMPARE_OP_ALWAYS
        };

        // VkDynamicState
        enum class dynamic_state : uint32_t {
            viewport = VK_DYNAMIC_STATE_VIEWPORT,
            scissor = VK_DYNAMIC_STATE_SCISSOR,
            line_width = VK_DYNAMIC_STATE_LINE_WIDTH,
            depth_bias = VK_DYNAMIC_STATE_DEPTH_BIAS,
            blend_constants = VK_DYNAMIC_STATE_BLEND_CONSTANTS,
            depth_bounds = VK_DYNAMIC_STATE_DEPTH_BOUNDS,
            stencil_compare_mask = VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
            stencil_write_mask = VK_DYNAMIC_STATE_STENCIL_WRITE_MASK,
            stencil_reference = VK_DYNAMIC_STATE_STENCIL_REFERENCE,
            cull_mode = VK_DYNAMIC_STATE_CULL_MODE,
            front_face = VK_DYNAMIC_STATE_FRONT_FACE,
            primitive_topology = VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
            viewport_with_count = VK_DYNAMIC_STATE_VIEWPORT_WITH_COUNT,
            scissor_with_count = VK_DYNAMIC_STATE_SCISSOR_WITH_COUNT,
            vertex_input_binding_stride =
              VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE,
            depth_test_enable = VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE,
            depth_write_enable = VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE,
            depth_compare_op = VK_DYNAMIC_STATE_DEPTH_COMPARE_OP,
            depth_bounds_test_enable =
              VK_DYNAMIC_STATE_DEPTH_BOUNDS_TEST_ENABLE,
            stencil_test_enable = VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE,
            stencil_op = VK_DYNAMIC_STATE_STENCIL_OP,
            rasterizer_discard_enable =
              VK_DYNAMIC_STATE_RASTERIZER_DISCARD_ENABLE,
            depth_bias_enable = VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
            primitive_restart_enable =
              VK_DYNAMIC_STATE_PRIMITIVE_RESTART_ENABLE,
            line_stipple = VK_DYNAMIC_STATE_LINE_STIPPLE,
            patch_control_points_ext =
              VK_DYNAMIC_STATE_PATCH_CONTROL_POINTS_EXT,
            logic_op_ext = VK_DYNAMIC_STATE_LOGIC_OP_EXT,
            color_write_enable_ext = VK_DYNAMIC_STATE_COLOR_WRITE_ENABLE_EXT,
            depth_clamp_enable_ext = VK_DYNAMIC_STATE_DEPTH_CLAMP_ENABLE_EXT,
            polygon_mode_ext = VK_DYNAMIC_STATE_POLYGON_MODE_EXT,
            rasterization_samples_ext =
              VK_DYNAMIC_STATE_RASTERIZATION_SAMPLES_EXT,
            sample_mask_ext = VK_DYNAMIC_STATE_SAMPLE_MASK_EXT,
            alpha_to_coverage_enable_ext =
              VK_DYNAMIC_STATE_ALPHA_TO_COVERAGE_ENABLE_EXT,
            alpha_to_one_enable_ext = VK_DYNAMIC_STATE_ALPHA_TO_ONE_ENABLE_EXT,
            logic_op_enable_ext = VK_DYNAMIC_STATE_LOGIC_OP_ENABLE_EXT,
            color_blend_enable_ext = VK_DYNAMIC_STATE_COLOR_BLEND_ENABLE_EXT,
            color_blend_equation_ext =
              VK_DYNAMIC_STATE_COLOR_BLEND_EQUATION_EXT,
            color_write_mask_ext = VK_DYNAMIC_STATE_COLOR_WRITE_MASK_EXT,
            tessellation_domain_origin_ext =
              VK_DYNAMIC_STATE_TESSELLATION_DOMAIN_ORIGIN_EXT,
            rasterization_stream_ext =
              VK_DYNAMIC_STATE_RASTERIZATION_STREAM_EXT,
            conservative_raster_mode_ext =
              VK_DYNAMIC_STATE_CONSERVATIVE_RASTERIZATION_MODE_EXT,
            extra_primitive_overestim_ext =
              VK_DYNAMIC_STATE_EXTRA_PRIMITIVE_OVERESTIMATION_SIZE_EXT,
            depth_clip_enable_ext = VK_DYNAMIC_STATE_DEPTH_CLIP_ENABLE_EXT,
            sample_locations_enable_ext =
              VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_ENABLE_EXT,
            color_blend_advanced_ext =
              VK_DYNAMIC_STATE_COLOR_BLEND_ADVANCED_EXT,
            provoking_vertex_mode_ext =
              VK_DYNAMIC_STATE_PROVOKING_VERTEX_MODE_EXT,
            line_rasterization_mode_ext =
              VK_DYNAMIC_STATE_LINE_RASTERIZATION_MODE_EXT,
            line_stipple_enable_ext = VK_DYNAMIC_STATE_LINE_STIPPLE_ENABLE_EXT,
            depth_clip_negative_one_ext =
              VK_DYNAMIC_STATE_DEPTH_CLIP_NEGATIVE_ONE_TO_ONE_EXT,
            viewport_w_scaling_nv = VK_DYNAMIC_STATE_VIEWPORT_W_SCALING_NV,
            discard_rectangle_ext = VK_DYNAMIC_STATE_DISCARD_RECTANGLE_EXT,
            discard_rectangle_enable_ext =
              VK_DYNAMIC_STATE_DISCARD_RECTANGLE_ENABLE_EXT,
            discard_rectangle_mode_ext =
              VK_DYNAMIC_STATE_DISCARD_RECTANGLE_MODE_EXT,
            sample_locations_ext = VK_DYNAMIC_STATE_SAMPLE_LOCATIONS_EXT,
            ray_tracing_stack_size_khr =
              VK_DYNAMIC_STATE_RAY_TRACING_PIPELINE_STACK_SIZE_KHR,
            shading_rate_palette_nv =
              VK_DYNAMIC_STATE_VIEWPORT_SHADING_RATE_PALETTE_NV,
            coarse_sample_order_nv =
              VK_DYNAMIC_STATE_VIEWPORT_COARSE_SAMPLE_ORDER_NV,
            exclusive_scissor_enable_nv =
              VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_ENABLE_NV,
            exclusive_scissor_nv = VK_DYNAMIC_STATE_EXCLUSIVE_SCISSOR_NV,
            fragment_shading_rate_khr =
              VK_DYNAMIC_STATE_FRAGMENT_SHADING_RATE_KHR,
            vertex_input_ext = VK_DYNAMIC_STATE_VERTEX_INPUT_EXT,
            viewport_swizzle_nv = VK_DYNAMIC_STATE_VIEWPORT_SWIZZLE_NV,
            coverage_to_color_enable_nv =
              VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_ENABLE_NV,
            coverage_to_color_location_nv =
              VK_DYNAMIC_STATE_COVERAGE_TO_COLOR_LOCATION_NV,
            coverage_modulation_mode_nv =
              VK_DYNAMIC_STATE_COVERAGE_MODULATION_MODE_NV,
            coverage_modulation_table_en_nv =
              VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_ENABLE_NV,
            coverage_modulation_table_nv =
              VK_DYNAMIC_STATE_COVERAGE_MODULATION_TABLE_NV,
            shading_rate_image_enable_nv =
              VK_DYNAMIC_STATE_SHADING_RATE_IMAGE_ENABLE_NV,
            representative_frag_test_nv =
              VK_DYNAMIC_STATE_REPRESENTATIVE_FRAGMENT_TEST_ENABLE_NV,
            coverage_reduction_mode_nv =
              VK_DYNAMIC_STATE_COVERAGE_REDUCTION_MODE_NV,
            attachment_feedback_loop_ext =
              VK_DYNAMIC_STATE_ATTACHMENT_FEEDBACK_LOOP_ENABLE_EXT,
            depth_clamp_range_ext = VK_DYNAMIC_STATE_DEPTH_CLAMP_RANGE_EXT
        };

        enum descriptor_type : uint8_t {
            uniform =
              VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, // represents
                                                 // VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
            storage =
              VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, // represents
                                                 // VK_DESCRIPTOR_TYPE_STORAGE_BUFFER
            combined_image_sampler =
              VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, // represents
                                                         // VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER
            sampled_only_image =
              VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, // represents
                                                // VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE
            storage_image = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
            uniform_texel_buffer = VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER,
            storage_texel_buffer = VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER,
            input_attachment = VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT,
        };

        enum class image_usage : uint32_t {
            transfer_src_bit = VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
            transfer_dst_bit = VK_IMAGE_USAGE_TRANSFER_DST_BIT,
            sampled_bit = VK_IMAGE_USAGE_SAMPLED_BIT,
            storage_bit = VK_IMAGE_USAGE_STORAGE_BIT,
            color_attachment_bit = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            depth_stencil_bit = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            transient_attachment_bit = VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT,
            input_attachment_bit = VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT,
            video_decide_dst_bit_khr = VK_IMAGE_USAGE_VIDEO_DECODE_DST_BIT_KHR,
            video_decode_src_bit_khr = VK_IMAGE_USAGE_VIDEO_DECODE_SRC_BIT_KHR,
            video_decode_dpb_bit_khr = VK_IMAGE_USAGE_VIDEO_DECODE_DPB_BIT_KHR,
            fragment_density_map_bit_ext =
              VK_IMAGE_USAGE_FRAGMENT_DENSITY_MAP_BIT_EXT,
            fragment_shading_rate_attachment_bit_khr =
              VK_IMAGE_USAGE_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
            host_transfer_bit_ext = VK_IMAGE_USAGE_HOST_TRANSFER_BIT_EXT,
            video_encode_dst_bit_khr = VK_IMAGE_USAGE_VIDEO_ENCODE_DST_BIT_KHR,
            video_encode_src_bit_khr = VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR,
            video_encode_dpb_bit_khr = VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR,
            attachment_feedback_loop_bit_ext =
              VK_IMAGE_USAGE_ATTACHMENT_FEEDBACK_LOOP_BIT_EXT,
            invocation_mask_bit_huawei =
              VK_IMAGE_USAGE_INVOCATION_MASK_BIT_HUAWEI,
            sample_weight_bit_qcom = VK_IMAGE_USAGE_SAMPLE_WEIGHT_BIT_QCOM,
            sample_block_mtch_bit_qcom =
              VK_IMAGE_USAGE_SAMPLE_BLOCK_MATCH_BIT_QCOM,
            shading_rate_image_bit_nv =
              VK_IMAGE_USAGE_SHADING_RATE_IMAGE_BIT_NV,
            max_enum_usage = VK_IMAGE_USAGE_FLAG_BITS_MAX_ENUM
        };

        enum sampler_address_mode : uint32_t {
            repeat = VK_SAMPLER_ADDRESS_MODE_REPEAT,
            mirrored_repeat = VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT,
            clamp_to_edge = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
            clamp_to_border = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER,
            mirror_clamp_to_edge = VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE,
            mirror_clamp_to_edge_khr =
              VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE_KHR,
            max_enum_address_mode = VK_SAMPLER_ADDRESS_MODE_MAX_ENUM
        };

        /**
         * @brief Refers to the input rate
         *
         * vertex - refers to most common rate. Indicates GPU to move next data
         * entry (next vertex data) into a buffer for every single vertex that's
         * processed.
         *       - Used for vertex attributes that change per vertex on the mesh
         *       - vertex attribute-only data
         *       - Per-object based specification in the next data entry
         *
         * instance - refers to data entry per-instance. Specifying to the GPU
         * that the data entry in the buffer is to be after the instance of the
         * object itself.
         *         - Typically used for instanced rendering. Specfying next
         * entry of data to be after instanced drawn, could be shared. Therefore
         * instance is an option to choose from if vertex data is across as a
         * per-instance basis.
         *        - instance-based specification next data entry
         *
         */
        enum class input_rate : uint32_t {
            vertex = VK_VERTEX_INPUT_RATE_VERTEX,
            instance = VK_VERTEX_INPUT_RATE_INSTANCE,
            max_enum = VK_VERTEX_INPUT_RATE_MAX_ENUM,
        };

        //! @brief Equivalent to doing VkSampleCountFlagBits but simplified
        enum class sample_bit : uint32_t {
            count_1 = VK_SAMPLE_COUNT_1_BIT,
            count_2 = VK_SAMPLE_COUNT_2_BIT,
            count_4 = VK_SAMPLE_COUNT_4_BIT,
            count_8 = VK_SAMPLE_COUNT_8_BIT,
            count_16 = VK_SAMPLE_COUNT_16_BIT,
            count_32 = VK_SAMPLE_COUNT_32_BIT,
            count_64 = VK_SAMPLE_COUNT_64_BIT,
            max_enum = VK_SAMPLE_COUNT_FLAG_BITS_MAX_ENUM
        };

        //! @brief Equivalent to VkAttachmentLoadOp
        enum class attachment_load : uint32_t {
            load = VK_ATTACHMENT_LOAD_OP_LOAD,           // LOAD_OP_LOAD
            clear = VK_ATTACHMENT_LOAD_OP_CLEAR,         // LOAD_OP_CLEAR
            dont_care = VK_ATTACHMENT_LOAD_OP_DONT_CARE, // lOAD_OP_DONT_CARE
            none_khr = VK_ATTACHMENT_LOAD_OP_NONE_KHR,   // LOAD_OP_NONE_KHR
            none_ext = VK_ATTACHMENT_LOAD_OP_NONE_KHR,   // LOAD_OP_NONE_EXT
            max_enum = VK_ATTACHMENT_LOAD_OP_MAX_ENUM,   // LOAD_OP_MAX_ENUM
        };

        //! @brief Equivalent to VkAttachmentStoreOp
        enum class attachment_store : uint32_t {
            store = VK_ATTACHMENT_STORE_OP_STORE,         // STORE_OP_STORE
            dont_care = VK_ATTACHMENT_STORE_OP_DONT_CARE, // STORE_OP_CLEAR
            none_khr = VK_ATTACHMENT_STORE_OP_NONE_KHR,   // STORE_OP_NONE
            none_qcom = VK_ATTACHMENT_STORE_OP_NONE_QCOM, // STORE_OP_NONE_EXT
            none_ext = VK_ATTACHMENT_STORE_OP_NONE_EXT,   // STORE_OP_NONE_KHR
            max_enum = VK_ATTACHMENT_STORE_OP_MAX_ENUM,   // STORE_OP_MAX_ENUM
        };

        enum class pipeline_stage_flags : uint32_t {
            top_of_pipe = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
            draw_indirect = VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT,
            vertex_input_bit = VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
            vertex_shader_bit =
              VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT,
            tesselation_control_shader_bit =
              VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT,
            tessellation_evaluation_shader_bit =
              VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT,
            geoemtry_shaders_bit = VK_PIPELINE_STAGE_GEOMETRY_SHADER_BIT,
            fragment_shaders_bit = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
            early_fragment_shader_bit =
              VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
            late_fragment_tests_bit = VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
            color_attachment_output =
              VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            compute_shader_bit = VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
            transient_bit = VK_PIPELINE_STAGE_TRANSFER_BIT,
            bottom_of_pipe = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
            host_bit = VK_PIPELINE_STAGE_HOST_BIT,
            all_graphics_bit = VK_PIPELINE_STAGE_ALL_GRAPHICS_BIT,
            all_commands_bit = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,
            none = VK_PIPELINE_STAGE_NONE,
            transform_feedback_bit_ext =
              VK_PIPELINE_STAGE_TRANSFORM_FEEDBACK_BIT_EXT,
            conditional_rendering_bit_ext =
              VK_PIPELINE_STAGE_CONDITIONAL_RENDERING_BIT_EXT,
            acceleration_build_bit_khr =
              VK_PIPELINE_STAGE_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            ray_tracing_shader_bit_khr =
              VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR,
            fragment_density_process_bit_ext =
              VK_PIPELINE_STAGE_FRAGMENT_DENSITY_PROCESS_BIT_EXT,
            command_preprocess_bit_nv =
              VK_PIPELINE_STAGE_COMMAND_PREPROCESS_BIT_NV,
            task_shader_bit_ext = VK_PIPELINE_STAGE_TASK_SHADER_BIT_EXT,
            mesh_shader_bit_ext = VK_PIPELINE_STAGE_MESH_SHADER_BIT_EXT,
            shading_rate_image_bit_nv =
              VK_PIPELINE_STAGE_SHADING_RATE_IMAGE_BIT_NV,
            ray_tracing_shader_bit_nv =
              VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_NV,
            task_shader_bit_nv = VK_PIPELINE_STAGE_TASK_SHADER_BIT_NV,
            mesh_shader_bit_nv = VK_PIPELINE_STAGE_MESH_SHADER_BIT_NV,
            none_khr = VK_PIPELINE_STAGE_NONE_KHR,
            flag_bits_max_enum = VK_PIPELINE_STAGE_FLAG_BITS_MAX_ENUM
        };

        /**
         * @brief This struct is used to specify a range of
         * subresources within an image.
         */
        struct image_subresource_range {
            image_aspect_flags aspect_mask = image_aspect_flags::color_bit;
            uint32_t base_mip_level = 0;
            uint32_t level_count = 1;
            uint32_t base_array_layer = 0;
            uint32_t layer_count = 1;
        };

        struct image_subresource {
            image_aspect_flags aspect_mask = image_aspect_flags::color_bit;
            uint32_t mip_levels = 1;
            uint32_t array_layers = 1;
        };

        /**
         * @brief These structs are used to specify the source of an image for
         * blitting operations. (image_source, image_blit, image_targets)
         */
        struct image_source {
            VkImage image;
            VkImageLayout layout;
        };

        struct subresource_range {
            image_aspect_flags aspect_mask;
            uint32_t mip_level = 0;
            uint32_t level_count = 1;
            uint32_t base_array_layer = 0;
            uint32_t layer_count = 1;
        };

        struct image_blit {
            subresource_range src;
            std::array<VkOffset3D, 2> src_offsets;
            subresource_range dst;
            std::array<VkOffset3D, 2> dst_offsets;
        };

        struct image_targets {
            image_source src;
            image_source dst;
        };

        enum class filter : uint32_t {
            nearest = VK_FILTER_NEAREST,
            linear = VK_FILTER_LINEAR,
            cubic_img = VK_FILTER_CUBIC_IMG,
            cubic_ext = VK_FILTER_CUBIC_EXT,
            cubic_arb = VK_FILTER_CUBIC_EXT,
            max_enum = VK_FILTER_MAX_ENUM
        };

        enum class dependency_flags : uint32_t {
            none = 0x000,
            region_bit = VK_DEPENDENCY_BY_REGION_BIT,
            device_group_bit = VK_DEPENDENCY_DEVICE_GROUP_BIT,
            view_local_bit = VK_DEPENDENCY_VIEW_LOCAL_BIT,
            feedback_loop_bit_ext = VK_DEPENDENCY_FEEDBACK_LOOP_BIT_EXT,
            // queue_family_ownership_transfer_use_all_stages_bit =
            //   VK_DEPENDENCY_QUEUE_FAMILY_OWNERSHIP_TRANSFER_USE_ALL_STAGES_BIT_KHR,
            // asymmetric_event_bit_khr =
            // VK_DEPENDENCY_ASYMMETRIC_EVENT_BIT_KHR,
        };

        // These are the new flags that are part of the Vulkan 1.3+
        // specification and are used for synchronization in the pipeline, etc.

        // They provide more granular control over the stages of the pipeline,
        // especially for ray tracing and other advanced features.

        // Any enum or parameters specified in v2 meaning these are
        // modern Vulkan-added parameters that are used for control.
        namespace v2 {

            struct physical_device_properties {
                void* next_ptr = nullptr;
            };

            enum class pipeline_stage_flags : uint64_t {
                top_of_pipe = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT_KHR,
                draw_indirect = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT_KHR,
                vertex_input_bit = VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT_KHR,
                vertex_shader_bit =
                  VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT_KHR,
                tesselation_control_shader_bit =
                  VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT_KHR,
                tessellation_evaluation_shader_bit =
                  VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT_KHR,
                geoemtry_shaders_bit =
                  VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT_KHR,
                fragment_shaders_bit =
                  VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR,
                early_fragment_shader_bit =
                  VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT_KHR,
                late_fragment_tests_bit =
                  VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT_KHR,
                color_attachment_output =
                  VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT_KHR,
                compute_shader_bit = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT_KHR,
                transfer_bit = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR,
                bottom_of_pipe = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT_KHR,
                host_bit = VK_PIPELINE_STAGE_2_HOST_BIT_KHR,
                all_graphics_bit = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT_KHR,
                all_commands_bit = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT_KHR,
                copy_bit = VK_PIPELINE_STAGE_2_COPY_BIT_KHR,
                resolve_bit = VK_PIPELINE_STAGE_2_RESOLVE_BIT_KHR,
                blit_bit = VK_PIPELINE_STAGE_2_BLIT_BIT,
                clear_bit = VK_PIPELINE_STAGE_2_CLEAR_BIT_KHR,
                index_input_bit = VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT_KHR,
                vertex_attribute_input_bit =
                  VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT_KHR,
                pre_rasterization_shaders_bit =
                  VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT_KHR,
                fragment_shading_rate_attachment_bit =
                  VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR,
                none = VK_PIPELINE_STAGE_2_NONE_KHR
            };

            enum class access_flags : uint64_t {
                none = VK_ACCESS_2_NONE_KHR,
                indirect_command_read_bit =
                  VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT_KHR,
                index_read_bit = VK_ACCESS_2_INDEX_READ_BIT_KHR,
                vertex_attribute_read_bit =
                  VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT_KHR,
                uniform_read_bit = VK_ACCESS_2_UNIFORM_READ_BIT_KHR,
                input_attachment_read_bit =
                  VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT_KHR,
                shader_read_bit = VK_ACCESS_2_SHADER_READ_BIT_KHR,
                shader_write_bit = VK_ACCESS_2_SHADER_WRITE_BIT_KHR,
                color_attachment_read_bit =
                  VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT_KHR,
                color_attachment_write_bit =
                  VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT_KHR,
                depth_stencil_attachment_read_bit =
                  VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT_KHR,
                depth_stencil_attachment_write_bit =
                  VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT_KHR,
                transfer_read_bit = VK_ACCESS_2_TRANSFER_READ_BIT_KHR,
                transfer_write_bit = VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR,
                host_read_bit = VK_ACCESS_2_HOST_READ_BIT_KHR,
                host_write_bit = VK_ACCESS_2_HOST_WRITE_BIT_KHR,
                memory_read_bit = VK_ACCESS_2_MEMORY_READ_BIT_KHR,
                memory_write_bit = VK_ACCESS_2_MEMORY_WRITE_BIT_KHR,
                shader_sampled_read_bit =
                  VK_ACCESS_2_SHADER_SAMPLED_READ_BIT_KHR,
                video_decode_read_bit = VK_ACCESS_2_VIDEO_DECODE_READ_BIT_KHR,
                video_decode_write_bit = VK_ACCESS_2_VIDEO_DECODE_WRITE_BIT_KHR,
                // sampler_heap_read_bit =
                // VK_ACCESS_2_SAMPLER_HEAP_READ_BIT_EXT, resource_heap_read_bit
                // = VK_ACCESS_2_RESOURCE_HEAP_READ_BIT_EXT,
                video_encode_read_bit = VK_ACCESS_2_VIDEO_ENCODE_READ_BIT_KHR,
                video_encode_write_bit = VK_ACCESS_2_VIDEO_ENCODE_WRITE_BIT_KHR,
                // shader_tile_attachment_read_bit =
                //   VK_ACCESS_2_SHADER_TILE_ATTACHMENT_READ_BIT_QCOM,
                // shader_tile_attachment_write_bit =
                //   VK_ACCESS_2_SHADER_TILE_ATTACHMENT_WRITE_BIT_QCOM,
                transform_feedback_write_bit =
                  VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT,
                transform_feedback_counter_read_bit =
                  VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT,
                transform_feedback_counter_write_bit =
                  VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT,
                conditional_rendering_read_bit =
                  VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT,
                command_preprocess_read_bit =
                  VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT,
                command_preprocess_write_bit =
                  VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT,
                fragment_shading_rate_attachment_read_bit =
                  VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR,
                shading_rate_image_read_bit =
                  VK_ACCESS_2_SHADING_RATE_IMAGE_READ_BIT_NV,
                acceleration_structure_read_bit =
                  VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR,
                acceleration_structure_write_bit =
                  VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
                fragment_density_map_read_bit =
                  VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT,
                color_attachment_read_noncoherent_bit =
                  VK_ACCESS_2_COLOR_ATTACHMENT_READ_NONCOHERENT_BIT_EXT,
                descriptor_buffer_read_bit =
                  VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT,
                invocation_mask_read_bit =
                  VK_ACCESS_2_INVOCATION_MASK_READ_BIT_HUAWEI,
                shader_binding_table_read_bit =
                  VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR,
                micromap_read_bit = VK_ACCESS_2_MICROMAP_READ_BIT_EXT,
                micromap_write_bit = VK_ACCESS_2_MICROMAP_WRITE_BIT_EXT,
                optical_flow_read_bit = VK_ACCESS_2_OPTICAL_FLOW_READ_BIT_NV,
                optical_flow_write_bit = VK_ACCESS_2_OPTICAL_FLOW_WRITE_BIT_NV,
                // data_graph_read_bit = VK_ACCESS_2_DATA_GRAPH_READ_BIT_ARM,
                // data_graph_write_bit = VK_ACCESS_2_DATA_GRAPH_WRITE_BIT_ARM,
                // memory_decompression_read_bit =
                //   VK_ACCESS_2_MEMORY_DECOMPRESSION_READ_BIT_EXT,
                // memory_decompression_write_bit =
                //   VK_ACCESS_2_MEMORY_DECOMPRESSION_WRITE_BIT_EXT
            };

            struct image_memory_barrier {
                VkImage image = nullptr;
                v2::pipeline_stage_flags src_stage_mask;
                v2::access_flags src_access_mask;
                v2::pipeline_stage_flags dst_stage_mask;
                v2::access_flags dst_access_mask;
                image_layout old_layout;
                image_layout new_layout;
                uint32_t src_queue_family_index = VK_QUEUE_FAMILY_IGNORED;
                uint32_t dst_queue_family_index = VK_QUEUE_FAMILY_IGNORED;
                image_subresource_range subresource_range{};
            };

            struct buffer_memory_barrier {
                VkBuffer buffer;
                uint64_t offset = 0;
                uint64_t size = 0;
                v2::pipeline_stage_flags src_stage;
                v2::access_flags src_access;
                v2::pipeline_stage_flags dst_stage;
                v2::access_flags dst_access;
                image_layout old_layout;
                image_layout new_layout;
                uint32_t src_queue_family_index = VK_QUEUE_FAMILY_IGNORED;
                uint32_t dst_queue_family_index = VK_QUEUE_FAMILY_IGNORED;
            };
        };

        //! @brief Equivalent to VkPipelineBindPoint
        enum class pipeline_bind_point : uint32_t {
            graphics =
              VK_PIPELINE_BIND_POINT_GRAPHICS, // VK_PIPELINE_BIND_POINT_GRAPHICS
            compute =
              VK_PIPELINE_BIND_POINT_COMPUTE, // VK_PIPELINE_BIND_POINT_COMPUTE
            ray_tracing_khr =
              VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR, // VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR
            subpass_shading_hauwei =
              VK_PIPELINE_BIND_POINT_SUBPASS_SHADING_HUAWEI, // VK_PIPELINE_BIND_POINT_SUBPASS_SHADING_HUAWEI
            ray_tracing_nv =
              VK_PIPELINE_BIND_POINT_RAY_TRACING_NV, // VK_PIPELINE_BIND_POINT_RAY_TRACING_NV
            max_enum =
              VK_PIPELINE_BIND_POINT_MAX_ENUM // VK_PIPELINE_BIND_POINT_MAX_ENUM
        };

        struct sampler_info {
            filter_range filter;
            sampler_address_mode address_mode_u = sampler_address_mode::repeat;
            sampler_address_mode address_mode_v = sampler_address_mode::repeat;
            sampler_address_mode address_mode_w = sampler_address_mode::repeat;
        };

        namespace ext {
            struct device_address_range {
                uint64_t address;
                uint64_t size;
            };

            struct host_address_range {
                void* address;
                uint64_t size;
            };

            struct image_descriptor_info {
                uint32_t flags;
                VkImage image;
                image_layout layout;
                VkImageViewType view_type;
                VkFormat format;
                VkComponentMapping components;
                image_aspect_flags aspect_flags;
                image_subresource_range subresource_range;
            };

            struct texel_buffer_descriptor_info {
                VkFormat format;
                device_address_range address_range;
            };

            struct resource_descriptor_data {
                image_descriptor_info image;
                texel_buffer_descriptor_info texel_buffer;
                device_address_range address_range;
            };

            struct resource_descriptor_info {
                descriptor_type type;
                resource_descriptor_data data;
            };

            struct heap_info {
                device_address_range heap_range;
                uint64_t reserve_range_offset;
                uint64_t reserve_range_size;
            };
            
            enum class spirv_resource_flags : uint32_t {
                all = VK_SPIRV_RESOURCE_TYPE_ALL_EXT,
                sampler_bit = VK_SPIRV_RESOURCE_TYPE_SAMPLER_BIT_EXT,
                sampled_image_bit = VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT,
                read_only_image_bit = VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT,
                read_write_image_bit = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT,
                combined_sampled_image_bit = VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT,
                uniform_buffer = VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT,
                read_only_storage_buffer = VK_SPIRV_RESOURCE_TYPE_READ_ONLY_STORAGE_BUFFER_BIT_EXT,
                read_write_storage_buffer = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT,
            };

            enum class descriptor_mapping_source : uint32_t {
                heap_with_constant_offset = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT,
                heap_with_push_index = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT,
                heap_with_indirect_index = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_EXT,
                heap_with_indirect_index_array = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_INDIRECT_INDEX_ARRAY_EXT,
                heap_with_data = VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_DATA_EXT,
                resource_heap_data = VK_DESCRIPTOR_MAPPING_SOURCE_RESOURCE_HEAP_DATA_EXT,
                push_data = VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_DATA_EXT,
                push_address = VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT,
                indirect_address = VK_DESCRIPTOR_MAPPING_SOURCE_INDIRECT_ADDRESS_EXT,
            };

            struct descriptor_mapping_source_constant_offset {
                uint32_t heap_offset;
                uint32_t heap_array_stride;
                std::span<const sampler_info> embedded_samplers;
                uint32_t sampler_heap_offset;
                uint32_t sampler_heap_array_stride;
            };


            struct descriptor_mapping_source_data {
                descriptor_mapping_source_constant_offset constant_offset;
            };

            /*

            Example:

            std::array<shader_descriptor_and_binding_mapping, 3> set_and_binding_mappings = {
                shader_descriptor_and_binding_mapping{
                    .descriptor_set = 0,
                    .first_binding = 0,
                    .binding_count = 1,
                    .resource_mask = spirv_resource_type::uniform_buffer_bit,
                    .source = descriptor_mapping_source::heap_with_constant_offset,
                    .source_data = {
                        .constant_offset = {
                            .heap_array_stride = static_cast<uint32_t>(bufferDescriptorSize),
                        },
                    },
                },
                shader_descriptor_and_binding_mapping{
                    .descriptor_set = 1,
                    .first_binding = 0,
                    .binding_count = 1,
                    .resource_maks = spirv_resource_type::sampled_image_bit,
                    .source = descriptor_mapping_source::heap_with_constant_offset,
                    .source_data = {
                        .constant_offset = {
                            .heap_offset = static_cast<uint32_t>(imageHeapOffset),
                            .heap_array_stride = static_cast<uint32_t>(imageDescriptorSize),
                        },
                    },
                },
                shader_descriptor_and_binding_mapping{
                    .descriptor_set = 2,
                    .first_binding = 0,
                    .binding_count = 1,
                    .resource_mask = spirv_resource_type::uniform_buffer_bit,
                    .source = descriptor_mapping_source::heap_with_constant_offset,
                    .source_data = {
                        .constant_offset = {
                            .heap_offset = static_cast<uint32_t>(samplerHeapOffset),
                            .heap_array_stride = static_cast<uint32_t>(samplerDescriptorSize),
                        },
                    },
                },
            };

            shader_descriptor_and_binding_mapping descriptor_and_binding_mappings = {
                .mappings = set_and_binding_mappings,
            };

            std::array<vk::shader_source, 2> sources = {
                vk::shader_source{
                    ....
                    .pNext = &descriptor_and_binding_mappings,
                },
                vk::shader_source{
                    ....
                    .pNext = &descriptor_and_binding_mappings,
                },
            };

            vk::shader_resource geometry_resource(logical_device, sources);

            // Needed for descriptor heaps
            bool use_descriptor_heaps = true;

            vk::pipeline_params pipeline_configuration = { ... };
            pipeline_configuration.enable_descriptor_heaps = use_descriptor_heaps;

            // Essentially does:

            // Checks if descriptor heaps are enabled we utilize this struct
            // This should check if both descriptor heaps and dynamic rendering are enabled!
            if(enable_descriptor_heaps) {
                VkPipelineCreateFlags2CreateInfo pipeline_create_flags_ci = {
                    .sType = VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO,
                    .pNext = &pipeline_rendering_ci,
                    .flags = VK_PIPELINE_CREATE_2_DESCRIPTOR_HEAP_BIT_EXT
                };
                pipeline_ci.pNext = &pipeline_create_flags_ci;
            }
            else {
                pipeline_ci.pNext = &pipeline_rendering_ci;
            }

            if(!enable_descriptor_heaps) {
                // When using descriptor heaps -- no longer need pipeline layouts
                // vkCreatePipelineLayout
            }


            */
            struct shader_descriptor_and_binding_mapping {
                uint32_t descriptor_set;
                uint32_t first_binding;
                uint32_t binding_count;
                spirv_resource_flags resource_mask;
                descriptor_mapping_source source;
                descriptor_mapping_source_data source_data;
            };

            struct shader_descriptor_and_binding_mapping_info {
                std::span<const shader_descriptor_and_binding_mapping> mappings={};
            };

        };

        struct viewport_params {
            float x = 0.f;
            float y = 0.f;
            float width = 0.f;
            float height = 0.f;
            float min_depth = 0.f;
            float max_depth = 1.f;
        };

        struct scissor_params {
            VkOffset2D offset{};
            VkExtent2D extent{};
        };

        /**
         * @brief Specifies a specific attachment that a renderpass may operate
         * using
         *
         * Renderpasses can consist of multiple attachment that can be specified
         * under this one struct to represent both the VkAttachmentDescription
         * and VkAttachmentReference
         */
        struct attachment {
            VkFormat format;
            image_layout layout; // specify for VkAttachmentReference
            sample_bit samples;
            attachment_load load;
            attachment_store store;
            attachment_load stencil_load;
            attachment_store stencil_store;
            image_layout initial_layout;
            image_layout final_layout;
        };

        /**
         *
         * @brief Rendering attachment specifically used for performing
         * attachments specifically for dynamic rendering.
         *
         */
        struct rendering_attachment {
            VkImageView image_view = nullptr;
            image_layout layout;
            resolved_mode_flags resolve_mode;
            VkImageView resolve_image_view = nullptr;
            image_layout resolve_image_layout;
            attachment_load load;
            attachment_store store;
            VkClearValue clear_values;
            VkClearValue depth_values;
        };

        // Set in VkPipelineRenderingCreateInfoKHR once to the pNext pointer
        struct rendering_input_attachment_index {
            std::span<uint32_t> color_attachment_inputs;
            uint32_t depth_attachment_input;
            uint32_t stencil_attachment_input;
        };

        /**
         *
         * @brief Performing begin/end semantics for rendering specifically when
         * dynamic rendering has been enabled.
         *
         */
        struct rendering_begin_parameters {
            uint32_t rendering_flags = 0;
            VkRect2D render_area{};
            uint32_t layer_count = 1;
            uint32_t view_mask = 0;
            std::span<const rendering_attachment> color_attachments{};
            const rendering_attachment depth_attachment{};
            const rendering_attachment stencil_attachment{};
        };

        struct renderpass_begin_params {
            VkExtent2D extent{};
            VkFramebuffer current_framebuffer = nullptr;
            std::array<float, 4> color;
            subpass_contents subpass;
        };

        //! @brief Bits that 1-to-1 map to VkCommandUsageFlags
        enum command_usage : uint32_t {
            one_time_submit =
              VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, // Represents
                                                           // VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
            renderpass_continue_bit =
              VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT, // Represents
                                                                // VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT
            simulatneous_use_bit =
              VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT, // Represents
                                                            // VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT
            max_bit =
              VK_COMMAND_BUFFER_USAGE_FLAG_BITS_MAX_ENUM // Represents
                                                         // VK_COMMAND_BUFFER_USAGE_FLAG_BITS_MAX_ENUM
        };

        struct group_count {
            uint32_t x = 1;
            uint32_t y = 1;
            uint32_t z = 1;
        };

        /**
         * @brief Wrapper enum class for VkMemoryPropertyFlags
         *
         * Defines the physical locations and CPU-to-GPU access behavior for
         * allocated memory heaps.
         *
         * @param device_local_bit
         * - Used for high-speed GPU access.
         * - Memory that is physically located on the GPU VRAM.
         * - Usage: Performant-critical resources such as vertex buffers,
         * framebuffers, textures, etc. CPU access is usually impossible unless
         * Bar-Resize is used.
         *
         * @param host_visible_bit
         * - Used for CPU-to-GPU transfers.
         * - Memory can be mapped to CPU-address space via vkMapMemory
         * - Usage: staging buffers. Allowing CPU to view and write data,
         * the GPU will start to use.
         *
         * @param host_coherent_bit
         * - Used for automatic synchronization
         * - Removes need for manual cache flushing/invalidation.
         * - Implies writing from CPU are automatically visible to the GPU (and
         * vice-versa).
         * - Usage: Combined with `host_visible_bit` for frequent updated data
         * (like uniform buffers) to avoid complex manual sync calls.
         *
         * @param host_cached_bit
         * - Used for fast CPU reads.
         * - Memory stored in CPU's L1/L2/L3 cache heirarchy.
         * - Implies massive performance boost for CPU reads. Without this, CPU
         * reads from host-visible memory which can be slow.
         * - Usage: Use when needing for Readback information such as retrieving
         * computed data on the GPU or analyzing results done in the compute
         * shaders, even.
         *
         * Additional Considerations: In cases `host_coherent_bit` is NOT set,
         * MUST manually call `vkInvalidateMappedMemoryRanges` before reading to
         * ensure the CPU cache isn't hoilding onto outdated data.
         *
         * @param lazily_allocated_bit
         * - Used for memory virtualization (mobile/tile-based optimziation).
         * - GPU doesn't actually allocated physical VRAM for this until the
         * moment it is accessed.
         * - Implies data stays "on-chip" (like depth-buffer or renderpass), it
         * may never be written to VRAM at all.
         * - Can be used to save massive amounts of battery/bandwidth on mobile
         * GPU's.
         * - Usage: Strictly for "Transient Attachments" (Depth/Stencil or MSAA
         * buffers) which are created and destroyed in a single renderpass.
         *
         * @param device_protected_bit
         * - Content Security (DRM)
         * - Places memory in a secure heap that cannot be read by the CPU or
         * non-protected GPU queue's.
         * - Prevents unauthorized memory scraping. If you try to copy this
         * memory to a non-protected buffer, this operation will fail.
         * - Usage: Critical data protection (video streaming/DRM) or sensitive
         * computed data.
         *
         * @param device_coherent_bit_amd
         * - Performs fine-grained GPU-to-GPU synchronization (on AMD hardware).
         * - Ensures memory writes from one GPU shader are immediately visible
         * to other parts of the GPU without explicit cache flushes.
         * - Usage: GPGPU or compute-heavy tasks on specifically AMD hardware
         * where manual barriers overhead is too high.
         *
         * @param rdma_capable_bit_nv
         * - Performs direct peer-to-peer transfer (to NVIDIA hardware).
         * - Allows for external devices (like 100GB NICs or other GPUs) to
         * read/write to this memory directly via Remote Direct Memory Access.
         * - Bypasses the GPU entirely for network-to-GPU transfers, reducing
         * latency close to near zero.
         * - Usage: Can be used if you need to set the memory property for
         * ultra-low latecy videop streaming
         *
         */
        enum memory_property : uint32_t {
            device_local_bit = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            host_visible_bit = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
            host_coherent_bit = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            host_cached_bit = VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
            lazily_allocated_bit = VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT,
            device_protected_bit = VK_MEMORY_PROPERTY_PROTECTED_BIT,
            device_coherent_bit_amd =
              VK_MEMORY_PROPERTY_DEVICE_COHERENT_BIT_AMD,
            device_uncached_bit_amd =
              VK_MEMORY_PROPERTY_DEVICE_UNCACHED_BIT_AMD,
            rdma_capable_bit_nv = VK_MEMORY_PROPERTY_RDMA_CAPABLE_BIT_NV,
            flag_bits_max_enum = VK_MEMORY_PROPERTY_FLAG_BITS_MAX_ENUM
        };

        enum memory_allocate_flags : uint64_t {
            device_mask_bit = VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT,
            device_address_bit = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT,
            device_address_capture_replay_bit =
              VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT,
            // zero_initialize_bit = VK_MEMORY_ALLOCATE_ZERO_INITIALIZE_BIT_EXT,
            device_mask_bit_khr = VK_MEMORY_ALLOCATE_DEVICE_MASK_BIT_KHR,
            device_address_bit_khr = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT,
            device_address_capture_replay_bit_khr =
              VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_CAPTURE_REPLAY_BIT
        };

        enum class shader_stage {
            vertex = VK_SHADER_STAGE_VERTEX_BIT,
            fragment = VK_SHADER_STAGE_FRAGMENT_BIT,
            compute = VK_SHADER_STAGE_COMPUTE_BIT,
            geometry = VK_SHADER_STAGE_GEOMETRY_BIT,
            all_graphics = VK_SHADER_STAGE_ALL_GRAPHICS,
            all = VK_SHADER_STAGE_ALL,
            raygen_khr = VK_SHADER_STAGE_RAYGEN_BIT_KHR,
            raygen_nv = VK_SHADER_STAGE_RAYGEN_BIT_NV,
            any_hit_khr = VK_SHADER_STAGE_ANY_HIT_BIT_KHR,
            closest_hit_khr = VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR,
            miss_bit_khr = VK_SHADER_STAGE_MISS_BIT_KHR,
            intersection_khr = VK_SHADER_STAGE_INTERSECTION_BIT_KHR,
            callable_bit_khr = VK_SHADER_STAGE_CALLABLE_BIT_KHR,
            task_bit_ext = VK_SHADER_STAGE_TASK_BIT_EXT,
            mesh_bit_ext = VK_SHADER_STAGE_MESH_BIT_EXT,
            supass_shading_huawei = VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI,
            undefined
        };

        struct push_constant_range {
            shader_stage stage;
            uint32_t offset = 0;
            uint32_t range = 0;
        };

        enum class descriptor_layout_flags : uint32_t {
            none = 0x00000000,
            update_after_bind_pool =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT, // represents
                                                                          // VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT
            push_descriptor_khr =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR, // represents
                                                                       // VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR
            descriptor_buffer_bit_ext =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT, // represents
                                                                         // VK_DESCRIPTOR_SET_LAYOUT_CREATE_DESCRIPTOR_BUFFER_BIT_EXT
            embedded_immutable_samplers_bit_ext =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT, // represents VK_DESCRIPTOR_SET_LAYOUT_CREATE_EMBEDDED_IMMUTABLE_SAMPLERS_BIT_EXT
            indirect_bindable_bit_nv =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV, // represents
                                                                        // VK_DESCRIPTOR_SET_LAYOUT_CREATE_INDIRECT_BINDABLE_BIT_NV
            host_only_pool_bit_ext =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT, // represents
                                                                      // VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_EXT
            per_stage_bit_nv =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV, // represents
                                                                // VK_DESCRIPTOR_SET_LAYOUT_CREATE_PER_STAGE_BIT_NV
            update_after_bind_pool_bit_ext =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT_EXT, // represents
                                                                              // VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT_EXT
            host_only_pool_bit_valve =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_VALVE, // represents
                                                                        // VK_DESCRIPTOR_SET_LAYOUT_CREATE_HOST_ONLY_POOL_BIT_VALVE
            flag_bits_max_enum =
              VK_DESCRIPTOR_SET_LAYOUT_CREATE_FLAG_BITS_MAX_ENUM // represents
                                                                 // VK_DESCRIPTOR_SET_LAYOUT_CREATE_FLAG_BITS_MAX_ENUM
        };

        enum class descriptor_bind_flags : uint32_t {
            update_after_bind =
              VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT, // represents
                                                           // VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT
            update_unused_while_pending =
              VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT, // represents
                                                                     // VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT
            partially_bound_bit =
              VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT, // represents
                                                         // VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT
            variable_descriptor_count_bit =
              VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT, // represents
                                                                   // VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT
        };

        //! @brief high-level specification for a shader source
        struct shader_source {
            std::string filename;
            shader_stage stage = shader_stage::undefined;
            void* next_ptr=nullptr; // used to extend VkShaderModule
        };

        //! @brief Represent the vulkan shader module that will get utilized by
        //! VkPipeline
        struct shader_handle {
            VkShaderModule module = nullptr;
            shader_stage stage = shader_stage::undefined;
            void* next_ptr = nullptr;
        };

        struct vertex_attribute_entry {
            uint32_t location;
            format format;
            uint32_t stride;
        };

        struct vertex_attribute {
            uint32_t binding;
            std::span<vertex_attribute_entry> entries;
            uint32_t stride;
            input_rate input_rate;
        };

        struct vertex_input {
            glm::vec3 position;
            glm::vec3 color;
            glm::vec3 normals;
            glm::vec2 uv;

            bool operator==(const vertex_input& other) const {
                return position == other.position and color == other.color and
                       uv == other.uv and normals == other.normals;
            }
        };

        //! @brief struct for copying from staging buffer to a destination
        struct buffer_copy_info {
            VkBuffer src;
            VkBuffer dst;
        };

        struct descriptor_binding_point {
            uint32_t binding;
            shader_stage stage;
        };

        struct descriptor_entry {
            descriptor_type type;
            descriptor_binding_point binding_point;
            uint32_t descriptor_count;
            descriptor_bind_flags flags;
        };

        struct write_image {
            VkSampler sampler = nullptr;
            VkImageView view = nullptr;
            image_layout layout;
        };
        struct write_buffer {
            VkBuffer buffer = nullptr;
            uint32_t offset = 0;
            uint32_t range = 0;
        };

        struct write_buffer_descriptor {
            uint32_t dst_binding;
            uint32_t dst_array_element = 0;
            std::span<const write_buffer> uniforms;
        };

        struct write_image_descriptor {
            uint32_t dst_binding;
            uint32_t dst_array_element = 0;
            std::span<const write_image> sample_images;
        };

        struct image_extent {
            uint32_t width = 1;
            uint32_t height = 1;
            uint32_t depth = 1;
        };

        struct image_params {
            image_extent extent{};
            VkFormat format = VK_FORMAT_UNDEFINED;
            memory_property property = memory_property::device_local_bit;
            uint32_t memory_mask = 0;
            image_aspect_flags aspect_mask = image_aspect_flags::color_bit;
            image_usage usage;
            VkImageCreateFlags image_flags = 0;
            VkImageViewType view_type = VK_IMAGE_VIEW_TYPE_2D;
            uint32_t mip_levels = 1;
            uint32_t array_layers = 1;
            // used by VkImageView
            image_subresource_range subresource_range = {};
            filter_range range{
                .min = VK_FILTER_LINEAR,
                .max = VK_FILTER_LINEAR,
            };
            uint32_t address_mode_u = sampler_address_mode::repeat;
            uint32_t addrses_mode_v = sampler_address_mode::repeat;
            uint32_t addrses_mode_w = sampler_address_mode::repeat;
        };

        struct buffer_image_copy {
            uint32_t offset = 0;
            uint32_t row_length = 0;
            uint32_t image_height = 0;
            image_aspect_flags aspect_mask = image_aspect_flags::color_bit;
            uint32_t mip_level = 0;
            uint32_t base_array_layer = 0;
            uint32_t layer_count = 1;
            image_extent image_offset{};
            image_extent image_extent{};
        };

        struct buffer_parameters {
            uint32_t memory_mask = 0;
            buffer_usage usage;
            memory_allocate_flags allocate_flags;
            VkSharingMode share_mode = VK_SHARING_MODE_EXCLUSIVE;
            const char* debug_name = nullptr;
            PFN_vkSetDebugUtilsObjectNameEXT vkSetDebugUtilsObjectNameEXT =
              nullptr;
        };

        // Used by vk::copy(const VkCommandBuffer& p_current,  )
        struct copy_info {
            uint32_t width;
            uint32_t height;
            uint32_t array_layers = 1;
        };

        struct image_barrier_info {
            VkFormat format;
            VkImageLayout old_layout;
            VkImageLayout new_layout;
            uint32_t level_count = 1;
            VkImageAspectFlagBits aspect = VK_IMAGE_ASPECT_COLOR_BIT;
            uint32_t base_array_count = 0;
            uint32_t layer_count = 1;
        };

        struct write_info {
            uint64_t offset = 0;
            uint64_t size_bytes = 0;
        };
    };
};