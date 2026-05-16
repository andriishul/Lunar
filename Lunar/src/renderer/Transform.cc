#include "Transform.hpp"
#include <math/transform.h>

namespace lunar 
{
	Transform::Transform()
	{
		setPosition(math::vec3(0.f));
		setScale(math::vec3(1.f));
		setRotation(math::quat(0.f, 0.f, 0.f, 1.f));
	}
	void Transform::setPosition(const math::vec3& t)
	{
		m_position = t;
		m_T = math::translate(t);
	}
	void Transform::setRotation(const math::quat& r)
	{
		m_rotation = r;
		m_R = math::quat_to_mat(r);
	}
	void Transform::setScale(const math::vec3& s)
	{
		m_scale = s;
		m_S = math::scale(s);
	}
	const math::vec3 Transform::getRight() const
	{
		math::vec4 x = getTransformationMat()[0];
		x = math::normalize(x);
		return math::vec3(x[0], x[1], x[2]);
	}
	const math::vec3 Transform::getUp() const
	{
		math::vec4 y = getTransformationMat()[1];
		y = math::normalize(y);
		return math::vec3(y[0], y[1], y[2]);
	}
	const math::vec3 Transform::getForward() const
	{
		math::vec4 z = getTransformationMat()[2];
		z = math::normalize(z);
		return math::vec3(z[0], z[1], z[2]);
	}
}