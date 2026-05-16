#pragma once
#include <math/types.h>

namespace lunar {
	
    // std140/std430-friendly struct
    struct MeshInstance
    {
        // OpenGL std140/std430: mat4 is 64 bytes, 16-byte aligned
        alignas(16) math::mat4 modelMatrix;

        int32_t materialIndex = -1;
        int32_t boneOffset = -1;
    };
}