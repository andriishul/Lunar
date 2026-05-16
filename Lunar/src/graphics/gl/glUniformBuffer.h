#pragma once
#include "..\UniformBuffer.h"

namespace lunar::opengl
{
	class LUNAR_EXPORT glUniformBuffer : public UniformBuffer
	{
	public:
		glUniformBuffer(uint32_t capacity);

		virtual ~glUniformBuffer() override;
		virtual void bind(uint32_t slot) const override;
		virtual void setData(const void* data, uint32_t size) override;
		virtual uint32_t id() const override { return m_id; }
		virtual uint32_t capacity() const override { return m_capacity; }
		virtual uint32_t max_capacity() const override { return m_maxCapacity; }
	private:
		uint32_t m_id, m_capacity, m_maxCapacity;
	};
}