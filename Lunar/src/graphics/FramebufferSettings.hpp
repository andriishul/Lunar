#pragma once
#include <core/core.h>

namespace lunar 
{
	struct FramebufferSettings
	{
		uint32_t width, height;

		bool msaa;

		uint32_t samples;
	};
}