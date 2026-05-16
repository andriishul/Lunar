#include "glVertexArray.h"
#include <glad/glad.h>

namespace lunar::opengl {

	glVertexArray::glVertexArray() 
	{
		glCreateVertexArrays(1, &m_id);
	}

	glVertexArray::~glVertexArray()
	{
		if (glIsVertexArray(m_id))
			glDeleteVertexArrays(1, &m_id);
	}

	void glVertexArray::bind() const
	{
		glBindVertexArray(m_id);
	}

	void glVertexArray::unbind() const
	{
		glBindVertexArray(0);
	}

	void glVertexArray::add_vertices(const VertexBuffer* vbo, const MemoryLayout& layout)
	{
		glVertexArrayVertexBuffer(m_id, 0, vbo->id(), 0, layout.stride());
		setupVertexAttribs(layout);
	}

	void glVertexArray::add_indices(const IndexBuffer* ibo)
	{
		glVertexArrayElementBuffer(m_id, ibo->id());
	}

	void glVertexArray::setupVertexAttribs(const MemoryLayout& layout) const
	{
		uint32_t index = 0;
		for (const auto& item : layout.elements)
		{
			glEnableVertexArrayAttrib(m_id, index);

			if (item.type == DATA_TYPE::FLOAT)
			{
				glVertexArrayAttribFormat(m_id, index, item.count, GL_FLOAT, item.normalized, item.offset);
			}
			else if (item.type == DATA_TYPE::INT)
			{
				glVertexArrayAttribIFormat(m_id, index, item.count, GL_INT, item.offset);
			}
			else if (item.type == DATA_TYPE::UNSIGNED_INT)
			{
				glVertexArrayAttribIFormat(m_id, index, item.count, GL_UNSIGNED_INT, item.offset);
			}

			glVertexArrayAttribBinding(m_id, index, 0);

			++index;
		}
	}
}