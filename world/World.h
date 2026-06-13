//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_WORLD_H
#define PUZZLE_GAME_ENGINE_WORLD_H
#include <vector>
#include "EntityId.h"
#include "GameColor.h"
#include "Entity.h"

struct World
{
    static constexpr float frameDt = 1 / 60.0f;
    GameColor backgroundColor = rayWhite;
    std::vector<Entity> entities;

    EntityId createEntity(float x, float y,
                          float vx, float vy,
                          float width, float height,
                          GameColor color);
};
#endif //PUZZLE_GAME_ENGINE_WORLD_H