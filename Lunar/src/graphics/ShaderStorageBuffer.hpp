#pragma once
#include <core/core.h>


namespace lunar {
	
	// Interface for a Shader Storage Buffer Object (SSBO) that can expand dynamically.
	class LUNAR_EXPORT ShaderStorageBuffer
	{
	public:
		virtual ~ShaderStorageBuffer() = default;

		virtual void bind(uint32_t slot) const = 0;
		virtual void update(const void* data, uint64_t size) = 0;
		virtual uint64_t capacity() const = 0;
		virtual uint64_t max_capacity() const = 0;
	};
}