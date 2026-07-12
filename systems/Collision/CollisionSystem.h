//
// Created by Elise Li on 2026/7/9.
//

#ifndef PUZZLE_GAME_ENGINE_COLLISIONSYSTEM_H
#define PUZZLE_GAME_ENGINE_COLLISIONSYSTEM_H

#include "game/Game.h"
#include <vector>

struct Collision
{
    Entity* a;
    Entity* b;
};

struct CollisionSystem
{
    std::vector<Collision> detect(Game& game);
    void resolve(Game& game, const std::vector<Collision>& collisions);

private:
    static void separate(Entity& a, const Entity& b);
};



#endif //PUZZLE_GAME_ENGINE_COLLISIONSYSTEM_H