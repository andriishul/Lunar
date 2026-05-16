#pragma once
#include <cstdint>
#include <vector>
#include <math/types.h>

namespace lunar 
{

	enum class Interpolation 
	{
		STEP,
		LINEAR,
		CUBICSPLINE
	};


	template<typename T>
	struct Keyframe
	{
		float_t time;
		T value;
		// TO DO IMPLEMENT CUBIC SPLINE
		//T outTangent, inTangent;
	};

	struct AnimationClip
	{
		std::string name;
		float_t duration = 0.f;

		struct Channel 
		{
			int32_t nodeIndex;
			//Interpolation interpolation;
			std::vector<Keyframe<math::vec3>> translation;
			std::vector<Keyframe<math::quat>> rotation;
			std::vector<Keyframe<math::vec3>> scale;
		};

		std::vector<Channel> channels;
	};
}