#pragma once
#include "mat.h"
#include "quat.h"

namespace lunar::math
{
    using quat = qua<float_t>;
   


    using vec2 = vec<float_t, 2>;
    using vec3 = vec<float_t, 3>;
    using vec4 = vec<float_t, 4>;

    using ivec4 = vec<int32_t, 4>;

    using mat3 = mat<float_t, 3, 3>;
    using mat4 = mat<float_t, 4, 4>;
}