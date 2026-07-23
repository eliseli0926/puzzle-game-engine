//
// Created by Elise Li on 2026/5/29.
//

#include "World.h"

EntityId World::createEntity(float x, float y, float vx, float vy,
                              float width, float height, float cWidth,
                              float cHeight, GameColor color, SpriteId spriteId)
{
    Entity e;
    e.x = x; e.y = y;
    e.vx = vx; e.vy = vy;
    e.width = width; e.height = height;
    e.cWidth = cWidth; e.cHeight = cHeight;
    e.color = color;
    e.spriteId = spriteId;
    entities.push_back(e);
    return EntityId{(uint32_t)(entities.size() - 1), 0};
}

Entity* World::findEntity(EntityId entityId)
{
    return &entities[entityId.EntityIndex];
}