//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_ENTITY_H
#define PUZZLE_GAME_ENGINE_ENTITY_H
#include "GameColor.h"
#include "EngineTypes.h"
#include "Animation/AnimationData.h"

struct Entity
{
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;

    float width;
    float height;
    float cX;
    float cY;
    float cWidth;
    float cHeight;

    float iX;
    float iY;
    float iWidth;
    float iHeight;

    float speed;

    GameColor color = blue;
    EntityType type;
    SpriteId spriteId = INVALID_SPRITE_ID;
    bool hasAnimation = false;
    AnimationData animationData;
};


#endif //PUZZLE_GAME_ENGINE_ENTITY_H