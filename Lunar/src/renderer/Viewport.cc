#include "Viewport.hpp"
#include "RenderTargetManager.hpp"
#include "CameraUploader.h"

namespace lunar 
{

	static inline CameraData getCameraData(const Camera& camera) 
	{
		return
		{
			.view = camera.getView(),
			.projection = camera.getProjection()
		};
	}

	struct Viewport::Impl 
	{
		void init(IGraphicsContext& gfx, ResourceManager& rm) 
		{
			m_cameraUploader.init(rm);
			m_renderTarget = std::make_unique<RenderTargetManager>(gfx);
		}

		std::unique_ptr<RenderTargetManager> m_renderTarget;
		CameraUploader m_cameraUploader{};
	};

	Viewport::Viewport(IGraphicsContext& gfx, ResourceManager& resources) 
		: m_impl(std::make_unique<Impl>()), m_gfx(gfx), m_rm(resources),
		m_activeCamera(LookAtCamera(math::vec3(0,0,5)))
	{
	}

	Viewport::~Viewport() = default;

	void Viewport::init(uint32_t initial_width, uint32_t initial_height)
	{
		m_impl->init(m_gfx, m_rm);
				
		onResize(initial_width, initial_height);
	}
	void Viewport::begin(float_t r, float_t g, float_t b, float_t a)
	{
		m_impl->m_renderTarget->bind();
		m_gfx.clear(r, g, b, a);
	}
	void Viewport::end()
	{
		if (m_activeCamera.isModified()) 
		{
			m_impl->m_cameraUploader.uploadCameraData(getCameraData(m_activeCamera));
			m_activeCamera.clearModified();
		}

		m_impl->m_cameraUploader.bind();
		m_impl->m_renderTarget->unbind();
	}
	void Viewport::onResize(uint32_t w, uint32_t h)
	{
		if (w > 0 && h > 0)
		{
			m_impl->m_renderTarget->resizeBuffers(w, h);
			m_activeCamera.setAspect(static_cast<float_t>(w / h));
		}
	}
}