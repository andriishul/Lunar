#pragma once
#include <vector>
#include <math/types.h>

namespace lunar 
{
    struct BindPose 
    {
        math::vec3 translation{ 0.f };
        math::quat rotation{ 0.f, 0.f, 0.f, 1.f };
        math::vec3 scale{ 1.f };
    };

    struct Skeleton
    {
        std::vector<int32_t> parents;
        std::vector<math::mat4> inverseBindMat; 

        std::vector<uint32_t> joints;        
        std::vector<uint32_t> evalOrder;

        std::vector<BindPose> bindPoses;
    };

}