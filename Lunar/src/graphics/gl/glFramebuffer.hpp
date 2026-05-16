#pragma once
#include "..\Framebuffer.hpp"

namespace lunar::opengl
{
	class LUNAR_EXPORT glFramebuffer : public Framebuffer
	{
	public:
		glFramebuffer();
		virtual ~glFramebuffer() override;

		virtual bool completed() const override;
		virtual uint32_t id() const { return m_id; }

		virtual void bind() override;
		virtual void resolve() override;
		virtual void complete() override;
		virtual void init(const FramebufferSettings& settings) override;

		virtual void addDepthAttachment() override;
		virtual void addColorAttachment() override;
	private:
		FramebufferSettings m_settings;
		uint32_t m_id;
		std::vector<std::unique_ptr<Attachment>> m_colorAttachments;
		std::unique_ptr<Attachment> m_depthAttachment;
	};
}