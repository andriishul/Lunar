#pragma once 
#include "AnimationClip.hpp"

namespace lunar 
{
    struct AnimationState
    {
        const AnimationClip* current = nullptr;
        const AnimationClip* next = nullptr;

        float_t time = 0.0f;
        float_t speed = 1.0f;

        float_t blendFactor = 0.0f;

        bool playing = false;
    };
}