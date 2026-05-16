#pragma once
#include "FramebufferSettings.hpp"

namespace lunar 
{
	class LUNAR_EXPORT Attachment
	{
	public:
		virtual ~Attachment() = default;
		virtual uint32_t id() const = 0;
	};
}