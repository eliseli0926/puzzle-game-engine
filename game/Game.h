//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_GAME_H
#define PUZZLE_GAME_ENGINE_GAME_H
#include <vector>

#include "world/Entity.h"
#include "world/MyCamera.h"
#include "world/EngineTypes.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Animation/SpriteManager.h"
#include "systems/Animation/AnimationSystem.h"

struct Game
{
    std::vector<Entity> entities;
    MyCamera camera;
    bool showCollider = false;
    SpriteManager spriteManager;
    AnimationSystem animationSystem;
    SpriteId playerSpriteId = spriteManager.createSprite("assets/sprites/player_run.png", 6, 4);
    AnimationTypeId walkDownAnimId = animationSystem.createAnimation(LOOP, 0.6f, 0, 6);
    AnimationTypeId walkUpAnimId = animationSystem.createAnimation(LOOP, 0.6f, 6, 6);
    AnimationTypeId walkLeftAnimId = animationSystem.createAnimation(LOOP, 0.6f, 12, 6);
    AnimationTypeId walkRightAnimId = animationSystem.createAnimation(LOOP, 0.6f, 18, 6);
    Entity player { .width = 0.2f,  .height = 0.2f, .cWidth = 0.1f, .cHeight = 0.1f, .speed = 0.5f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };
    Entity leftBorder { .x = -1.0f,  .width = 0.05f,  .height = 1.05f, .cWidth = 0.05f, .cHeight = 1.05f, .color = blue,  .type = ENTITY_TYPE_BORDER };
    Entity rightBorder { .x = 1.0f,  .width = 0.05f,  .height = 1.05f, .cWidth = 0.05f, .cHeight = 1.05f, .color = blue,  .type = ENTITY_TYPE_BORDER };
    Entity topBorder { .y = 0.5f,  .width = 2.0f,  .height = 0.05f, .cWidth = 2.0f, .cHeight = 0.05f, .color = blue,  .type = ENTITY_TYPE_BORDER };
    Entity bottomBorder { .y = -0.5f,  .width = 2.0f,  .height = 0.05f, .cWidth = 2.0f, .cHeight = 0.05f, .color = blue,  .type = ENTITY_TYPE_BORDER };


    void onStart();
    void Update(InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_GAME_H