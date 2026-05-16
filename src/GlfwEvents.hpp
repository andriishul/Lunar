#pragma once
#include <shared/IEvents.hpp>

class GLFWEvents : public lunar::IEvents
{
public:
	GLFWEvents(const void* handle);

	virtual event<float, float>& onCursorPos() override { return CursorPosCallback; }
	virtual event<float, float>& onScroll() override { return ScrollCallback; }
	virtual void_event& onWindowFocus() override { return WindowFocusCallback; }
	// Pass width/height so the engine can update glViewport
	virtual event<float, float>& onFramebufferResize() override { return FramebufferResizeCallback; }
	// key, action (press/release), mods (shift/alt/ctrl)
	virtual event<int, int, int>& onKey() override { return KeyCallback; }

	// button, action, mods
	virtual event<int, int, int>& onMouseButton() override { return MouseButtonCallback; }
private:
	event<float, float> CursorPosCallback, ScrollCallback, FramebufferResizeCallback;
	event<int, int, int> KeyCallback, MouseButtonCallback;
	void_event WindowFocusCallback;
};