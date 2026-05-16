#include "glUniformBuffer.h"
#include <glad/glad.h>
namespace lunar::opengl
{
	glUniformBuffer::glUniformBuffer(uint32_t capacity) : m_capacity(capacity)
	{
		GLint max_cap = 0;
		glGetIntegerv(GL_MAX_UNIFORM_BLOCK_SIZE, &max_cap);

		m_maxCapacity = max_cap;

		glCreateBuffers(1, &m_id);

		glNamedBufferStorage(m_id, capacity, nullptr, GL_DYNAMIC_STORAGE_BIT);
	}
	glUniformBuffer::~glUniformBuffer()
	{
		if (glIsBuffer(m_id))
			glDeleteBuffers(1, &m_id);
	}
	void glUniformBuffer::bind(uint32_t slot) const
	{
		glBindBufferBase(GL_UNIFORM_BUFFER, slot, m_id);
	}
	void glUniformBuffer::setData(const void* data, uint32_t size)
	{
		if (size <= m_capacity) 
		{
			glNamedBufferSubData(m_id, 0, size, data);
		}
	}
}