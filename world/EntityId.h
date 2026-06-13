//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_ENTITYID_H
#define PUZZLE_GAME_ENGINE_ENTITYID_H
#include <cstdint>

struct EntityId
{
    uint32_t EntityIndex;
    uint32_t generation;
    bool operator==(const EntityId& entityId) const;
};

#endif //PUZZLE_GAME_ENGINE_ENTITYID_H