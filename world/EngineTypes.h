//
// Created by Elise Li on 2026/6/13.
//

#ifndef PUZZLE_GAME_ENGINE_ENTITYTYPES_H
#define PUZZLE_GAME_ENGINE_ENTITYTYPES_H

#include <cstdint>

constexpr float frameDt = 1 / 60.0f;

using EntityTypeId = uint16_t;
using SpriteId = uint16_t;
constexpr SpriteId INVALID_SPRITE_ID = 0;
using AnimationTypeId = uint16_t;
constexpr AnimationTypeId INVALID_ANIMATION_TYPE_ID = 0;

enum EntityType : EntityTypeId
{
    ENTITY_TYPE_NONE,
    ENTITY_TYPE_PLAYER,
    ENTITY_TYPE_HOUSE_13,
    ENTITY_TYPE_HOUSE_14,
    ENTITY_TYPE_HOUSE_15,
    ENTITY_TYPE_HOUSE_16,
    ENTITY_TYPE_HOUSE_17,
    ENTITY_TYPE_HOUSE_18,
    ENTITY_TYPE_HOUSE_19,
    ENTITY_TYPE_CHURCH,
};

struct EntityId
{
    uint32_t EntityIndex;
    uint32_t generation;
    bool operator==(const EntityId& entityId) const;
};


#endif //PUZZLE_GAME_ENGINE_ENTITYTYPES_H