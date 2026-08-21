//
// Created by Elise Li on 2026/8/16.
//

#ifndef PUZZLE_GAME_ENGINE_DIALOGUESYSTEM_H
#define PUZZLE_GAME_ENGINE_DIALOGUESYSTEM_H
#include <string>

struct Game;
struct InputManager;

struct DialogueSystem
{
    bool active = false;
    std::string text;

    void update(Game& game, InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_DIALOGUESYSTEM_H