#pragma once
#include "../Buffer.h"

namespace lunar::opengl {

	class LUNAR_EXPORT glVertexBuffer : public VertexBuffer
	{
	public:
		glVertexBuffer(const void* data, uint32_t capacity);
		glVertexBuffer(uint32_t capacity);
		virtual ~glVertexBuffer() override;

		virtual void set_data(const void* data, uint32_t capacity) override;

		uint32_t id() const override { return m_id; }
		uint32_t capacity() const override { return m_capacity; }
	private:
		bool m_static;
		uint32_t m_id, m_capacity;
	};

	class LUNAR_EXPORT glIndexBuffer : public IndexBuffer
	{
	public:
		glIndexBuffer(const uint32_t* indices, uint32_t capacity);
		glIndexBuffer(uint32_t capacity);
		virtual ~glIndexBuffer() override;

		virtual void set_data(const uint32_t* indices, uint32_t capacity) override;

		virtual uint32_t id() const override { return m_id; }
		uint32_t capacity() const override { return m_capacity; }
	private:
		bool m_static;
		uint32_t m_id, m_capacity;
	};
}