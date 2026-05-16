#pragma once
#include <core/core.h>

namespace lunar 
{
	class LUNAR_EXPORT VertexBuffer
	{
	public:
		virtual ~VertexBuffer() = default;

		virtual void set_data(const void* data, uint32_t capacity) = 0;

		virtual uint32_t id() const = 0;
		virtual uint32_t capacity() const = 0;
	};

	class LUNAR_EXPORT IndexBuffer
	{
	public:
		virtual ~IndexBuffer() = default;

		virtual void set_data(const uint32_t* indices, uint32_t capacity) = 0;

		virtual uint32_t id() const = 0;
		virtual uint32_t capacity() const = 0;
	};
}