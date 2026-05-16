#pragma once
#include <core/core.h>
#include <cstdint>
#include <vector>

namespace lunar::glb::material_loader
{
	struct GLBimage
	{
		// Image format: number of channels loaded for each texture category
		enum class GLBformat : uint8_t
		{
			r = 1, // occlusion (R8)
			rg = 2, // metallic-roughness (RG8)
			rgb = 3, // normal (RGB8) or emissive (RGB8)
			rgba = 4  // baseColor (RGBA8 / sRGBA8)
		};

		GLBimage(const GLBimage&) = delete;
		GLBimage& operator=(const GLBimage&) = delete;


		GLBimage();
		GLBimage(GLBimage&& rv) noexcept;
		GLBimage(const std::byte* buffer, uint32_t size, GLBformat image_format);

		GLBimage& operator=(GLBimage&& rv) noexcept;
		
		std::vector<std::byte> pixels;
		uint32_t width, height;
		GLBformat format;
	};


}