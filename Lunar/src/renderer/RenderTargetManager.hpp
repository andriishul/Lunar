#pragma once
#include <graphics/IGraphicsContext.hpp>

namespace lunar 
{
	class RenderTargetManager 
	{
	public:
		inline RenderTargetManager(IGraphicsContext& gfx) :
			m_frameBuffer(gfx.createFramebuffer())
		{
			
		}

		inline ~RenderTargetManager() = default;

		inline void resizeBuffers(uint32_t width, uint32_t height)
		{
			// Multisampled framebuffer (8x MSAA)
			FramebufferSettings settings
			{
				.width = width,
				.height = height,
				.msaa = true,
				.samples = 8
			};

			m_frameBuffer->init(settings);
			m_frameBuffer->addColorAttachment();
			m_frameBuffer->addDepthAttachment();
			m_frameBuffer->complete();

			if (!m_frameBuffer->completed())
			{
				LOG(MSAA_FBO_NOT_COMPLETED) << LOG_ENDL;
				return;
			}
		}

		inline void bind()
		{
			m_frameBuffer->bind();
		}

		inline void unbind()
		{
			if(m_frameBuffer)
				m_frameBuffer->resolve();
		}

	private:
		std::unique_ptr<Framebuffer> m_frameBuffer;
	};

}