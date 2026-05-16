#include "glBuffer.h"
#include <glad/glad.h>

namespace lunar::opengl {

	glVertexBuffer::glVertexBuffer(const void* data, uint32_t capacity) : m_capacity(capacity), m_static(true)
	{
		glCreateBuffers(1, &m_id);
		glNamedBufferStorage(m_id, capacity, data, 0);
	}

	glVertexBuffer::glVertexBuffer(uint32_t capacity): m_capacity(capacity), m_static(false)
	{
		glCreateBuffers(1, &m_id);
		glNamedBufferStorage(m_id, capacity, nullptr, GL_DYNAMIC_STORAGE_BIT);
	}

	glVertexBuffer::~glVertexBuffer()
	{
		if (glIsBuffer(m_id))
			glDeleteBuffers(1, &m_id);
	}

	void glVertexBuffer::set_data(const void* data, uint32_t size)
	{
		if (!m_static && m_capacity >= size) 
		{
			glNamedBufferSubData(m_id, 0, size, data);
		}
	}

	glIndexBuffer::glIndexBuffer(const uint32_t* indices, uint32_t capacity) : m_capacity(capacity), m_static(true)
	{
		glCreateBuffers(1, &m_id);
		glNamedBufferStorage(m_id, capacity, indices, 0);
	}

	glIndexBuffer::glIndexBuffer(uint32_t capacity) : m_capacity(capacity), m_static(false)
	{
		glCreateBuffers(1, &m_id);
		glNamedBufferStorage(m_id, capacity, nullptr, GL_DYNAMIC_STORAGE_BIT);
	}

	glIndexBuffer::~glIndexBuffer()
	{
		if (glIsBuffer(m_id))
			glDeleteBuffers(1, &m_id);
	}

	void glIndexBuffer::set_data(const uint32_t* indices, uint32_t size)
	{
		if (!m_static && m_capacity >= size)
		{
			glNamedBufferSubData(m_id, 0, size, indices);
		}
	}
}