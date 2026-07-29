//
// Created by Elise Li on 2026/7/15.
//

#ifndef PUZZLE_GAME_ENGINE_ANIMATIONSYSTEM_H
#define PUZZLE_GAME_ENGINE_ANIMATIONSYSTEM_H
#include <cstdint>
#include <vector>

#include "Sprite.h"
#include "world/EngineTypes.h"
#include "world/Entity.h"

struct Game;

enum AnimationPlaybackMode : uint8_t
{
    LOOP,
    STOP_AT_BEGINNING,
    STOP_AT_END,
};

struct AnimationType
{
    AnimationPlaybackMode playbackMode;
    float defaultDurationS;

    const uint16_t startFrameIndex;
    const uint16_t frameCount;
    uint16_t getCurrentFrameIndex(float progress);
};

class AnimationSystem
{
    std::vector<AnimationType> animations;

public:
    AnimationTypeId createAnimation(AnimationPlaybackMode, float defaultDurationS, uint16_t startFrameIndex = 0, uint16_t frameCount = 0);
    static void startAnimation(Entity& entity, AnimationTypeId animationTypeId, float speed = 1);
    static void startAnimation(Game& game, EntityId entityId, AnimationTypeId animationTypeId, float speed = 1);
    static void stopAnimation(Entity& entity);
    AnimationType* getAnimation(AnimationTypeId animationTypeId);

    void updateEntity(Entity& entity, float dt);
    void update(Game& game, float dt);
};


#endif //PUZZLE_GAME_ENGINE_ANIMATIONSYSTEM_H