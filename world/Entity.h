//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_ENTITY_H
#define PUZZLE_GAME_ENGINE_ENTITY_H
#include "GameColor.h"
#include "EntityTypes.h"

struct Entity
{
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;

    float width;
    float height;
    float speed;

    GameColor color = blue;
    EntityType type;
};


#endif //PUZZLE_GAME_ENGINE_ENTITY_H