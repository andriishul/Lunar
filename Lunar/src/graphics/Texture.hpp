#pragma once
#include <core/core.h>

namespace lunar {


	enum class TEXTURE_TYPE : uint8_t
	{
		R8 = 1,
		RG8 = 2,
		RGB8 = 3,
		RGBA8 = 4
	};

	struct TextureSpecs
	{
		uint32_t width, height;
		TEXTURE_TYPE type;
	};


	struct TextureSource
	{
		const std::byte* pixels;
		uint32_t width, height;
		TEXTURE_TYPE type;
	};


	class LUNAR_EXPORT BindlessTexture
	{
		public:
			virtual ~BindlessTexture() = default;
			
			virtual uint64_t get_handle() const = 0;
			virtual  TextureSpecs get_specs() const = 0;
	};

	
}