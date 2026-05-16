#pragma once
#include "MeshRange.hpp"
#include "Node.hpp"

#include "../animation/Skeleton.hpp"
#include "../animation/AnimationClip.hpp"

#include <vector>

namespace lunar
{
	struct Model
	{
		uint32_t hVAO = UINT32_MAX;

		std::vector<Material> materials;
		std::vector<MeshRange> meshes;
		std::vector<Node> nodes;
		std::vector<Skeleton> skeletons;
		std::vector<AnimationClip> clips;
	};
}