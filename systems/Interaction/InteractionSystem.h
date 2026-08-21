//
// Created by Elise Li on 2026/8/16.
//

#ifndef PUZZLE_GAME_ENGINE_INTERACTIONSYSTEM_H
#define PUZZLE_GAME_ENGINE_INTERACTIONSYSTEM_H
#include "world/Entity.h"

struct Game;

struct InteractionSystem
{
    Entity* nearbyEntity = nullptr;

    void update(Game& game);
    void showKnockPrompt(Game& game) const;
    void showManholeCoverPrompt(Game& game) const;
};


#endif //PUZZLE_GAME_ENGINE_INTERACTIONSYSTEM_H