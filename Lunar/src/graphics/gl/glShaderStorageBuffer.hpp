#pragma once
#include "../ShaderStorageBuffer.hpp"

namespace lunar::opengl
{
	class glShaderStorageBuffer : public ShaderStorageBuffer
	{
	public:
		glShaderStorageBuffer(uint32_t initial_capacity);
		virtual ~glShaderStorageBuffer() override;
		virtual void bind(uint32_t slot) const override;
		virtual void update(const void*, uint64_t size) override;
		virtual uint64_t capacity() const override { return m_capacity; }
		virtual uint64_t max_capacity() const { return m_maxCapacity; }
	private:
		uint32_t m_id;
		uint64_t m_capacity, m_maxCapacity;
	};
}