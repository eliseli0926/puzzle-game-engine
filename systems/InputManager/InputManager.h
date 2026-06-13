//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_INPUTMANAGER_H
#define PUZZLE_GAME_ENGINE_INPUTMANAGER_H

struct InputManager
{
    bool moveLeft = false;
    bool moveRight = false;

    void Update();
};


#endif //PUZZLE_GAME_ENGINE_INPUTMANAGER_H