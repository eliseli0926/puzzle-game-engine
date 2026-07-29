//
// Created by Elise Li on 2026/7/15.
//

#include "AnimationSystem.h"
#include "game/Game.h"

uint16_t AnimationType::getCurrentFrameIndex(float progress)
{
    auto frameOffset = static_cast<uint16_t>(progress * frameCount);
    if (frameOffset > frameCount - 1)
        frameOffset = frameCount - 1;
    return startFrameIndex + frameOffset;
}

AnimationTypeId AnimationSystem::createAnimation( AnimationPlaybackMode playbackMode, float defaultDurationS, uint16_t startFrameIndex, uint16_t frameCount)
{
    animations.push_back(AnimationType{playbackMode, defaultDurationS, startFrameIndex, frameCount});
    return animations.size();
}

void AnimationSystem::startAnimation(Entity& entity, AnimationTypeId animationTypeId, float speed)
{
    auto& animation = entity.animationData;
    animation.animationTypeId = animationTypeId;
    animation.speed = speed;
    animation.progress = 0;
    animation.state = AnimationData::PLAYING;
}

void AnimationSystem::startAnimation(Game& game, EntityId entityId, AnimationTypeId animationTypeId, float speed)
{
    auto* entity = game.findEntity(entityId);
    if (!entity)
        return;

    startAnimation(*entity, animationTypeId, speed);
}

void AnimationSystem::stopAnimation(Entity& entity)
{
    entity.animationData.progress = 0;
    entity.animationData.state = AnimationData::PAUSED;
}

AnimationType* AnimationSystem::getAnimation(AnimationTypeId animationTypeId)
{
    return &animations[animationTypeId - 1];
}

void AnimationSystem::updateEntity(Entity& entity, float dt)
{
    auto& entityAnimation = entity.animationData;
    if (entityAnimation.state == AnimationData::PAUSED)
        return;

    AnimationType& animationDefinition = animations[entityAnimation.animationTypeId - 1];
    entityAnimation.progress += entityAnimation.speed * dt / animationDefinition.defaultDurationS;

    if (entityAnimation.progress >= 1.0f)
    {
        switch (animationDefinition.playbackMode)
        {
        case STOP_AT_BEGINNING:
            entityAnimation.progress = 0;
            entityAnimation.state = AnimationData::State::PAUSED;
            break;
        case STOP_AT_END:
            entityAnimation.progress = 1;
            entityAnimation.state = AnimationData::State::PAUSED;
            break;
        case LOOP:
            entityAnimation.progress = entityAnimation.progress - static_cast<int>(entityAnimation.progress);
            break;
        }
    }
}

void AnimationSystem::update(Game& game, float dt)
{
    for (auto& entity : game.entities)
        updateEntity(entity, dt);
    updateEntity(game.player, dt);
}