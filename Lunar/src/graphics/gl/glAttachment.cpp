#include "glAttachment.hpp"
#include <glad/glad.h>

namespace lunar::opengl
{
	glTextureAttachment::glTextureAttachment(const FramebufferSettings& settings) : m_id(0)
	{
		if (settings.msaa)
		{
			glCreateTextures(GL_TEXTURE_2D_MULTISAMPLE, 1, &m_id);
			glTextureStorage2DMultisample(m_id, settings.samples, GL_RGBA16F, settings.width, settings.height, GL_TRUE);
		}
		else 
		{
			glCreateTextures(GL_TEXTURE_2D, 1, &m_id);
			glTextureStorage2D(m_id, 1, GL_RGBA8, settings.width, settings.height);
		}
	}

	glTextureAttachment::~glTextureAttachment()
	{
		if (glIsTexture(m_id))
			glDeleteTextures(1, &m_id);
	}


	glRenderBufferAttachment::glRenderBufferAttachment(const FramebufferSettings& settings)
	{
		glCreateRenderbuffers(1, &m_id);
		if (settings.msaa)
			glNamedRenderbufferStorageMultisample(m_id, settings.samples, GL_DEPTH24_STENCIL8, settings.width, settings.height);
		else
			glNamedRenderbufferStorage(m_id, GL_DEPTH24_STENCIL8, settings.width, settings.height);
	}
	
	glRenderBufferAttachment::~glRenderBufferAttachment()
	{
		if (glIsRenderbuffer(m_id))
			glDeleteRenderbuffers(1, &m_id);
	}
	
}
