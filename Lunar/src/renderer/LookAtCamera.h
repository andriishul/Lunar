#pragma once
#include "Camera.hpp"
#include <math/trigonometry.h>

namespace lunar 
{
	class LookAtCamera : public Camera
	{
	public:
		LookAtCamera(const math::vec3& position, 
			float_t aspect = 16.f / 9.f, 
			const math::vec3& target = math::vec3{0.f, 0.f, 0.f}, 
			const math::vec3& up = math::vec3{0.f, 1.f, 0.f}, 
			float_t fov = math::to_radians(45.f));

		void setUp(const math::vec3& up) { m_Up = up; markModified(); }
		void setAspect(float_t aspect) { m_Aspect = aspect; markModified(); }
		void setFov(float_t fov) { m_Fov = fov; markModified(); }
		void setPosition(const math::vec3& position) { m_Position = position; markModified(); }
		void setTarget(const math::vec3& target) { m_Target = target; markModified(); }
		

		const auto getAspect() const { return m_Aspect; }
		const auto getFov() const { return m_Fov; }
		const auto getPosition() const { return m_Position; }
		const auto getUp() const { return m_Up; }
		const auto getTarget() const { return m_Target; }

		virtual math::mat4 getView() const override;
		virtual math::mat4 getProjection() const override;
	private:
		math::vec3 m_Up, m_Position, m_Target;
		float_t m_Aspect = 16.f / 9.f, m_Fov;
	};
}