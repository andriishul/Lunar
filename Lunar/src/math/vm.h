#pragma once
#include "types.h"
#include "trigonometry.h"

namespace lunar::math {

	inline mat4 lookAt(vec3 eye, vec3 center, vec3 up)
	{
		vec3 f = normalize(center - eye);

		vec3 r = normalize(cross(f, up));
		vec3 u = cross(r, f);

		mat4 m(
			mat3(
				r[0], u[0], -f[0],
				r[1], u[1], -f[1],
				r[2], u[2], -f[2]
			));
		m = transpose(m);
		m[3][0] = -dot(r, eye);
		m[3][1] = -dot(u, eye);
		m[3][2] = dot(f, eye);
		m[3][3] = 1.0f;

		return m;
	}

	inline mat4 perspective(float_t fov, float_t aspect, float_t near, float_t far)
	{
		mat4 m{};

		m[0][0] = float_t(1 / (aspect * std::tan(fov / 2)));
		m[1][1] = float_t(1 / std::tan(fov / 2));
		m[2][2] = float_t((far + near) / (near - far));
		m[2][3] = float_t(-1);
		m[3][2] = float_t((2 * far * near) / (near - far));

		return m;
	}
}