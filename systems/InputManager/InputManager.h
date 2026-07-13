//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_INPUTMANAGER_H
#define PUZZLE_GAME_ENGINE_INPUTMANAGER_H

struct InputManager
{
    bool moveLeft = false;
    bool moveRight = false;
    bool moveUp = false;
    bool moveDown = false;

    bool cameraUp = false;
    bool cameraDown = false;
    bool cameraLeft = false;
    bool cameraRight = false;
    bool cameraLatch = false;

    bool showCollider = false;

    void Update();
};


#endif //PUZZLE_GAME_ENGINE_INPUTMANAGER_H