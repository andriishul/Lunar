#pragma once
#include <math/types.h>

namespace lunar 
{
	class Camera 
	{
	public:
		void markModified() { m_isModified = true; }
		void clearModified() { m_isModified = false; } 
		bool isModified() const { return m_isModified; }

		virtual math::mat4 getView() const = 0;
		virtual math::mat4 getProjection() const = 0;
	private:
		bool m_isModified = true;
	};
}