#include "LookAtCamera.h"
#include <math/vm.h>

namespace lunar 
{
	LookAtCamera::LookAtCamera(const math::vec3& position, 
		float_t aspect, const math::vec3& target, 
		const math::vec3& up, float_t fov)
	{
		setPosition(position);
		setAspect(aspect);
		setTarget(target);
		setUp(up);
		setFov(fov);
	}
	math::mat4 LookAtCamera::getView() const
	{
		return math::lookAt(m_Position, m_Target, m_Up);
	}
	math::mat4 LookAtCamera::getProjection() const
	{
		return math::perspective(m_Fov, m_Aspect, 0.1f, 100.f);
	}
}