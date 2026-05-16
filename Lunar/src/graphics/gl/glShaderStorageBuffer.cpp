#include "glShaderStorageBuffer.hpp"
#include <glad/glad.h>
namespace lunar::opengl
{
	glShaderStorageBuffer::glShaderStorageBuffer(uint32_t initial_capacity)
		: m_capacity(initial_capacity)
	{
		GLint64 max_cap = 0;
		glGetInteger64v(GL_MAX_SHADER_STORAGE_BLOCK_SIZE, &max_cap);

		m_maxCapacity = max_cap;

		glCreateBuffers(1, &m_id);

		glNamedBufferStorage(m_id, initial_capacity, nullptr, GL_DYNAMIC_STORAGE_BIT);
	}
	glShaderStorageBuffer::~glShaderStorageBuffer()
	{
		if(glIsBuffer(m_id))
			glDeleteBuffers(1, &m_id);
	}
	void glShaderStorageBuffer::bind(uint32_t slot) const
	{
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, m_id);
	}
	void glShaderStorageBuffer::update(const void* data, uint64_t size)
	{
		if (size > m_capacity) 
		{
			uint32_t new_capacity = (size > m_capacity * 2) ? size : m_capacity * 2;

			if (new_capacity > m_maxCapacity) 
			{
				LOG(GL_SSBO_LIMIT) << "Maximum shader storage block size reached: " << new_capacity << " bytes." << LOG_ENDL;
				return;
			}

			if (glIsBuffer(m_id)) 
				glDeleteBuffers(1, &m_id);
			

			glCreateBuffers(1, &m_id);

			m_capacity = new_capacity;
			glNamedBufferStorage(m_id, m_capacity, data, GL_DYNAMIC_STORAGE_BIT);
		}
		else 
		{
			glNamedBufferSubData(m_id, 0, size, data);
		}
	}
}