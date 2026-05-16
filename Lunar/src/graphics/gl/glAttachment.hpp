#pragma once
#include "..\Attachment.hpp"

namespace lunar::opengl
{
	class LUNAR_EXPORT glTextureAttachment : public Attachment
	{
	public:
		glTextureAttachment(const FramebufferSettings& settings);
		virtual ~glTextureAttachment() override;
		virtual uint32_t id() const override { return m_id; }
	private:
		uint32_t m_id;
	};

	class LUNAR_EXPORT glRenderBufferAttachment : public Attachment
	{
	public:
		glRenderBufferAttachment(const FramebufferSettings& settings);
		virtual uint32_t id() const override { return m_id; }
		virtual ~glRenderBufferAttachment() override;
	private:
		uint32_t m_id;
	};
}