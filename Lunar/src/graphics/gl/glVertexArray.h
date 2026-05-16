#pragma once
#include "../VertexArray.h"

namespace lunar::opengl {
	class LUNAR_EXPORT glVertexArray : public VertexArray
	{
	public:
		glVertexArray();
		virtual ~glVertexArray() override;

		virtual void bind() const override;
		virtual void unbind() const override;

		virtual void add_vertices(const VertexBuffer*, const MemoryLayout&) override;
		virtual void add_indices(const IndexBuffer*) override;
	private:
		void setupVertexAttribs(const MemoryLayout& layout) const;
		uint32_t m_id;
	};
}