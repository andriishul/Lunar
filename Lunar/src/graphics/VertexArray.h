#pragma once
#include "Buffer.h"
#include "MemoryLayout.h"

namespace lunar {
	// TODO: One VAO -> One VBO -> One IBO
	class LUNAR_EXPORT VertexArray
	{
	public:
		virtual ~VertexArray() = default;
		virtual void bind() const = 0;
		virtual void unbind() const = 0;
		virtual void add_vertices(const VertexBuffer*, const MemoryLayout&) = 0;
		virtual void add_indices(const IndexBuffer*) = 0;
	};


}