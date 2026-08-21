//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_INPUTMANAGER_H
#define PUZZLE_GAME_ENGINE_INPUTMANAGER_H
#include "world/Entity.h"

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
    bool showInteraction = false;
    bool showInventory = false;
    bool showGrid = false;
    bool showGridBounds = false;
    bool showInstructions = false;

    bool mouseLeftClicked = false;
    bool enterPressed = false;
    int mouseScreenX = 0;
    int mouseScreenY = 0;

    bool speedup = false;

    bool mouseLeftDown = false;
    bool mouseLeftReleased = false;

    void Update();
};


#endif //PUZZLE_GAME_ENGINE_INPUTMANAGER_H