#include "glFramebuffer.hpp"
#include "glAttachment.hpp"
#include <glad/glad.h>

namespace lunar::opengl
{
	glFramebuffer::glFramebuffer() : m_id(0) 
	{
		m_settings =
		{
			.width = 0,
			.height = 0,
			.msaa = 0,
			.samples = 0
		};
	}

	glFramebuffer::~glFramebuffer()
	{
		if (glIsFramebuffer(m_id))
			glDeleteFramebuffers(1, &m_id);
	}

	bool glFramebuffer::completed() const
	{
		return glCheckNamedFramebufferStatus(m_id, GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
	}
	void glFramebuffer::addDepthAttachment()
	{
		std::unique_ptr<Attachment> rbo(new glRenderBufferAttachment(m_settings));
		glNamedFramebufferRenderbuffer(m_id, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo->id());
		m_depthAttachment = std::move(rbo);
	}
	void glFramebuffer::addColorAttachment()
	{
		uint32_t index = (uint32_t)m_colorAttachments.size();

		std::unique_ptr<Attachment> tex(new glTextureAttachment(m_settings));
		glNamedFramebufferTexture(m_id, GL_COLOR_ATTACHMENT0 + index, tex->id(), 0);
		m_colorAttachments.emplace_back(std::move(tex));
	}
	void glFramebuffer::bind()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, m_id);
		glViewport(0, 0, m_settings.width, m_settings.height);
	}
	void glFramebuffer::resolve()
	{
		glBindFramebuffer(GL_READ_FRAMEBUFFER, m_id);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

		glBlitFramebuffer(
			0, 0, m_settings.width, m_settings.height,
			0, 0, m_settings.width, m_settings.height,
			GL_COLOR_BUFFER_BIT,
			GL_NEAREST
		);
	}
	void glFramebuffer::complete()
	{
		std::vector<GLenum> drawBuffers;
		drawBuffers.resize(m_colorAttachments.size());

		for (uint32_t i = 0; i < drawBuffers.size(); ++i)
			drawBuffers[i] = GL_COLOR_ATTACHMENT0 + i;

		if (!m_colorAttachments.empty())
			glNamedFramebufferDrawBuffers(
				m_id,
				(GLsizei)drawBuffers.size(),
				drawBuffers.data()
			);
	}
	void glFramebuffer::init(const FramebufferSettings& settings)
	{
		if(m_id > 0)
			glDeleteFramebuffers(1, &m_id);
		
		glCreateFramebuffers(1, &m_id);
		if(m_depthAttachment)
			m_depthAttachment.reset();
		if(!m_colorAttachments.empty())
			m_colorAttachments.clear();

		m_settings = settings;
	}
}