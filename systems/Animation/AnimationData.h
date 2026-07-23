//
// Created by Elise Li on 2026/7/15.
//

#ifndef GAME_ENGINE_ANIMATION_H
#define GAME_ENGINE_ANIMATION_H
#include <cstdint>

#include "world/EngineTypes.h"
struct AnimationData
{
    enum State : uint8_t
    {
        PLAYING, PAUSED
    };

    AnimationTypeId animationTypeId = INVALID_ANIMATION_TYPE_ID;
    float progress = 0.0f;
    float speed = 1.0f;
    State state = PAUSED;
};


#endif //GAME_ENGINE_ANIMATION_H