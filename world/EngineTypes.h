//
// Created by Elise Li on 2026/6/13.
//

#ifndef PUZZLE_GAME_ENGINE_ENTITYTYPES_H
#define PUZZLE_GAME_ENGINE_ENTITYTYPES_H

#include <cstdint>

using EntityTypeId = uint16_t;
using SpriteId = uint16_t;

enum EntityType : EntityTypeId
{
    ENTITY_TYPE_PLAYER,
    ENTITY_TYPE_BORDER,
};

struct EntityId
{
    uint32_t EntityIndex;
    uint32_t generation;
    bool operator==(const EntityId& entityId) const;
};


#endif //PUZZLE_GAME_ENGINE_ENTITYTYPES_H