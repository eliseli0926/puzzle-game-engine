//
// Created by Elise Li on 2026/7/9.
//

#include "CollisionSystem.h"
#include <cmath>

static bool overlaps(const Entity& a, const Entity& b)
{
    return std::abs(a.x + a.cX - b.x - b.cX) < (a.cWidth + b.cWidth) / 2.0f
        && std::abs(a.y + a.cY - b.y - b.cY) < (a.cHeight + b.cHeight) / 2.0f;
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
    float overlapX = (a.cWidth + b.cWidth) / 2.0f - std::abs(a.x + a.cX - b.x - b.cX);
    float overlapY = (a.cHeight + b.cHeight) / 2.0f - std::abs(a.y + a.cY - b.y - b.cY);
    if (overlapX < overlapY)
    {
        if (a.x + a.cX < b.x + b.cY) a.x -= overlapX;
        else a.x += overlapX;
    }
    else
    {
        if (a.y + a.cY < b.y + b.cY) a.y -= overlapY;
        else a.y += overlapY;
    }
}