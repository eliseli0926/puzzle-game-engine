//
// Created by Elise Li on 2026/7/9.
//

#include "CollisionSystem.h"
#include <cmath>

static bool overlaps(const Entity& a, const Entity& b)
{
    return std::abs(a.x - b.x) < (a.cWidth + b.cWidth) / 2.0f
        && std::abs(a.y - b.y) < (a.cHeight + b.cHeight) / 2.0f;
}

std::vector<Collision> CollisionSystem::detect(Game& game)
{
    std::vector<Collision> collisions;
    for (auto& e : game.entities)
    {
        if (e.cWidth == 0 || e.cHeight == 0) continue;
        if (overlaps(game.player, e))
        {
            collisions.push_back({&game.player, &e});
        }
    }
    return collisions;
}

void CollisionSystem::resolve(Game& game, const std::vector<Collision>& collisions)
{
    for (auto& col : collisions)
        separate(*col.a, *col.b);
}

void CollisionSystem::separate(Entity& a, const Entity& b)
{
    float overlapX = (a.cWidth + b.cWidth) / 2.0f - std::abs(a.x - b.x);
    float overlapY = (a.cHeight + b.cHeight) / 2.0f - std::abs(a.y - b.y);
    if (overlapX < overlapY)
    {
        if (a.x < b.x) a.x -= overlapX;
        else a.x += overlapX;
    }
    else
    {
        if (a.y < b.y) a.y -= overlapY;
        else a.y += overlapY;
    }
}