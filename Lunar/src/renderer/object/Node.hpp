#pragma once
#include <math/types.h>

namespace lunar 
{
    struct Node
    {
        int32_t parent = -1;
        math::vec3 scale{ 1.f };
        math::vec3 translation{ 0.f };
        math::quat rotation { 0.f, 0.f, 0.f, 1.f };
    };
}