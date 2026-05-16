#pragma once
#include <core/core.h>

namespace lunar {
	// Interface for a fixed-size Uniform Buffer Object (UBO).
	class LUNAR_EXPORT UniformBuffer
	{
	public:
		virtual ~UniformBuffer() = default;
		virtual void bind(uint32_t slot) const = 0;
		virtual void setData(const void* data, uint32_t size) = 0;
		virtual uint32_t id() const = 0;
		virtual uint32_t capacity() const = 0;
		virtual uint32_t max_capacity() const = 0;
	};
}