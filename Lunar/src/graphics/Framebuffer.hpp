#pragma once
#include "Attachment.hpp"

namespace lunar 
{
	class LUNAR_EXPORT Framebuffer 
	{
	public:
		virtual ~Framebuffer() = default;


		virtual bool completed() const = 0;

		virtual uint32_t id() const = 0;

		virtual void init(const FramebufferSettings& settings) = 0;
		virtual void complete() = 0;
		virtual void addDepthAttachment() = 0;
		virtual void addColorAttachment() = 0;
		virtual void bind() = 0;
		virtual void resolve() = 0;
	};
}