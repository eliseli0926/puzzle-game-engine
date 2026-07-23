//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_WORLD_H
#define PUZZLE_GAME_ENGINE_WORLD_H
#include <vector>
#include "GameColor.h"
#include "Entity.h"

constexpr float frameDt = 1 / 60.0f;

struct World
{
    GameColor backgroundColor = rayWhite;
    std::vector<Entity> entities;

    EntityId createEntity(float x, float y,
                          float vx, float vy,
                          float width, float height,
                          float cWidth, float cHeight,
                          GameColor color,
                          SpriteId spriteId);
    Entity* findEntity(EntityId entityId);
};
#endif //PUZZLE_GAME_ENGINE_WORLD_H