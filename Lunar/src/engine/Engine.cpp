#include "Engine.hpp"
#include <graphics/IGraphicsContext.hpp> 
#include <renderer/AssetManager.hpp>
#include <renderer/Renderer.hpp>
#include <renderer/Viewport.hpp>

namespace lunar {

	struct Engine::Impl 
	{
		Engine::Impl() :
			m_graphics(IGraphicsContext::createGL())
		{
			m_resources = std::make_unique<ResourceManager>(*m_graphics);
			m_assets = std::make_unique<AssetManager>(*m_resources);
			m_renderer = std::make_unique<Renderer>(*m_resources);
			m_viewport = std::make_unique<Viewport>(*m_graphics, *m_resources);
		}

		void init(const void* proc) 
		{
			m_graphics->init(proc);
			m_assets->Init();
			m_renderer->init();
			// HARDCODED: Should hide it!!!
			m_graphics->set_depth_test(true);
		}

		std::unique_ptr<IGraphicsContext> m_graphics;
		std::unique_ptr<ResourceManager> m_resources;
		std::unique_ptr<AssetManager> m_assets;
		std::unique_ptr<Renderer> m_renderer;
		std::unique_ptr<Viewport> m_viewport;
	};

	Engine::Engine() : m_impl(std::make_unique<Impl>()), m_pActiveScene(nullptr)
	{
			
	}
	Engine::~Engine() = default;

	void Engine::init(IEvents& events, uint32_t w, 
		uint32_t h, const void* PROC)
	{
		m_impl->init(PROC);
		m_impl->m_viewport->init(w, h);

		events.onMouseButton() = bind_mem_fn(&Engine::onMouse, this);
		events.onCursorPos() = bind_mem_fn(&Engine::onCursorPos, this);
		events.onFramebufferResize() = bind_mem_fn(&Engine::onResize, this);
		events.onScroll() = bind_mem_fn(&Engine::onScroll, this);
	}

	void Engine::setActiveScene(Scene& scene) 
	{
		if (m_pActiveScene)
		{
			m_pActiveScene->destroy(*m_impl->m_assets);
		}
		m_pActiveScene = &scene; 
		m_pActiveScene->init(*m_impl->m_assets);
	}


	void Engine::update(float_t deltaTime)
	{
		if (m_pActiveScene)
			m_pActiveScene->update(deltaTime);
	}

	void Engine::render()
	{
		m_impl->m_viewport->begin(0.1, 0.1, 0.4, 1.0);
		{
			m_pActiveScene->render(*m_impl->m_renderer, *m_impl->m_graphics);
		}
		m_impl->m_viewport->end();
	}
	
	void Engine::onCursorPos(float_t x, float_t y)
	{
		if (!m_leftMouseButtonPressed) return;

		if (m_firstMouse) 
		{
			m_lastX = x; m_lastY = y;
			m_firstMouse = false;
		}

		float_t dx = x - m_lastX;
		float_t dy = m_lastY - y;
		m_lastX = x; m_lastY = y;

		auto& camera = m_impl->m_viewport->getActiveCamera();
		math::vec3 position = camera.getPosition();
		math::vec3 target = camera.getTarget();

		math::vec3 forward = math::normalize(target - position);
		math::vec3 right = math::normalize(math::cross(forward, camera.getUp()));
		math::vec3 up = math::normalize(math::cross(right, forward));

		float_t sensitivity = 0.025f;
		math::vec3 rightNudge = right * (-dx * sensitivity);
		math::vec3 upNudge = up * (-dy * sensitivity);

		math::vec3 combinedNudge = rightNudge + upNudge;
		math::vec3 movedPos = position + combinedNudge;

		float_t originalRadius = math::length(position - target);
		math::vec3 newDirection = math::normalize(movedPos - target);

		math::vec3 finalOrbitPosition = target + (newDirection * originalRadius);

		camera.setPosition(finalOrbitPosition);

	}
	void Engine::onResize(uint32_t w, uint32_t h)
	{
		m_impl->m_viewport->onResize(w, h);
	}
	void lunar::Engine::onScroll(float_t x, float_t y)
	{
		auto& camera = m_impl->m_viewport->getActiveCamera();
		auto position = camera.getPosition();
		auto forward = math::normalize(camera.getTarget() - position);

		float_t scrollSpeed = 0.5f;

		math::vec3 newPos = position + (forward * y * scrollSpeed);

		camera.setPosition(newPos);
	}

	void Engine::onMouse(int32_t button, int32_t action, int32_t mods) 
	{
		if (button == 0) // Left Button
		{ 
			if (action == 1) 
			{
				m_leftMouseButtonPressed = true;
			}
			else if (action == 0) 
			{
				m_leftMouseButtonPressed = false;
				m_firstMouse = true;
			}
		}
	}
}