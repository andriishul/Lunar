#pragma once
#include <core/core.h>
#include <math/types.h>

namespace lunar 
{
	struct LUNAR_EXPORT Transform 
	{
	public:
		Transform();

		void setPosition(const math::vec3& t);
		void setRotation(const math::quat& r);
		void setScale(const math::vec3& s);

		const auto& getPosition() const { return m_position; }
		const auto& getRotation() const { return m_rotation; }
		const auto& getScale() const { return m_scale; }

		const math::vec3 getRight() const;
		const math::vec3 getUp() const;
		const math::vec3 getForward() const;

		const math::mat4 getTransformationMat() const { return m_T * m_R * m_S; }

	private:
		math::vec3 m_position;
		math::quat m_rotation;
		math::vec3 m_scale;
		math::mat4 m_T, m_R, m_S;
	};
}