//
// Created by Elise Li on 2026/7/23.
//

#ifndef PUZZLE_GAME_ENGINE_INVENTORY_H
#define PUZZLE_GAME_ENGINE_INVENTORY_H

#include <vector>
#include "world/EngineTypes.h"

struct Game;

struct Inventory
{
    std::vector<EntityId> items;
    uint8_t selectedSlot = 0;
    uint8_t nextEmptySlot = 0;
    void loadInventory(Game& game);
    void updateInventory(Game& game);
};


#endif //PUZZLE_GAME_ENGINE_INVENTORY_H