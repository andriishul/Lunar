#pragma once
#include <math/types.h>

namespace lunar 
{
	// std140/std430-friendly struct
	struct CameraData
	{
		math::mat4 view;
		math::mat4 projection;
	};
}