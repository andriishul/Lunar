#pragma once
#include <shared/IEvents.hpp>
#include <renderer/Scene.hpp>

namespace lunar
{
	class LUNAR_EXPORT Engine 
	{
	public:
		Engine();
		~Engine();

		void init(IEvents& events, uint32_t w, uint32_t h, const void* PROC);
		// TODO: Create scene managment system
		void setActiveScene(Scene& scene);

		void update(float_t deltaTime);
		void render();
	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
		Scene* m_pActiveScene;
		void onResize(uint32_t w, uint32_t h);
		void onScroll(float_t x, float_t y);
		void onCursorPos(float_t x, float_t y);
		// TODO: Reimplemnt using a structured MouseEvent object
		void onMouse(int32_t button, int32_t action, int32_t mods);
		bool m_leftMouseButtonPressed = false, m_firstMouse = false;

		float_t m_lastX, m_lastY;
	};

}