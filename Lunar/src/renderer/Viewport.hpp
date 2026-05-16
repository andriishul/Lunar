#pragma once
#include <core/core.h>
#include "LookAtCamera.h"


namespace lunar 
{
	struct ResourceManager;
	struct IGraphicsContext;
	class LUNAR_EXPORT Viewport
	{
	public:
		Viewport(IGraphicsContext& gfx, ResourceManager& resources);
		~Viewport();
		
		void init(uint32_t initial_width, uint32_t initial_height);
		
		void begin(float_t r, float_t g, float_t b, float_t a);
		void end();

		LookAtCamera& getActiveCamera() { return m_activeCamera; }

		void onResize(uint32_t w, uint32_t h);
	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
		LookAtCamera m_activeCamera;
		IGraphicsContext& m_gfx;
		ResourceManager& m_rm;
	};
}