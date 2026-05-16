#pragma once
#include <core/core.h>

namespace lunar {

	class IEvents
	{
	public:
		virtual ~IEvents() = default;
		virtual event<float_t, float_t>& onCursorPos() = 0;
		virtual event<float_t, float_t>& onScroll() = 0;
		virtual void_event& onWindowFocus() = 0;
		

		virtual event<float_t, float_t>& onFramebufferResize() = 0;
		// key, action (press/release), mods (shift/alt/ctrl)
		// TODO: Refactor into a structured KeyEvent object
		virtual event<int32_t, int32_t, int32_t>& onKey() = 0;

		// button, action, mods
		// TODO: Refactor into a structured MouseEvent object
		virtual event<int32_t, int32_t, int32_t>& onMouseButton() = 0;
	};
}