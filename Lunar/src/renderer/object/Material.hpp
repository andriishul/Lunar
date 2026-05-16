#pragma once
#include <math/types.h>

namespace lunar 
{
	// std140/std430-friendly struct
	struct Material 
	{
		/* 
		OpenGL: 

		vec4 -> 16-byte size, 16-byte alignment; 
		vec3 -> 12-byte size, 16-byte alignment 
		
		*/

		alignas(16) math::vec4 baseColorFactor{ 1.0f, 1.0f, 1.0f, 1.0f };
		alignas(16) math::vec3 emissiveFactor{ 0.0f, 0.0f, 0.0f };

		float_t roughnessFactor = 1.0f;
		float_t metallicFactor = 1.0f;
		float_t normalScale = 1.0f;
		float_t occlusionStrength = 1.0f;
		
		int32_t alphaMode = 0;
		float_t alphaCutoff = 0.5f;
		int32_t doubleSided = 1;

		// Samplers
		uint64_t baseColor = 0;
		uint64_t normal = 0; 
		uint64_t metallicRoughness = 0;
		uint64_t occlusion = 0;
		uint64_t emissive = 0;
	};

}