#pragma once
#include "Material.hpp"

namespace lunar 
{
	struct MeshRange
	{
		uint32_t indexOffset = 0;
		uint32_t indexCount = 0;

		uint32_t vertexOffset = 0;
		uint32_t vertexCount = 0;

		int32_t materialId = -1;

		bool skinned = false;

		int32_t skinIndex = -1;
		int32_t nodeIndex = -1;

		bool isIndexed() const { return indexCount > 0; }
	};	
}