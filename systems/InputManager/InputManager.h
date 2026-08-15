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
    bool showInventory = false;
    bool showGrid = false;
    bool showGridBounds = false;

    bool mouseLeftClicked = false;
    int mouseScreenX = 0;
    int mouseScreenY = 0;

    bool speedup = false;

    void Update();
    bool isMouseOnEntity(Entity entity) const;
};


#endif //PUZZLE_GAME_ENGINE_INPUTMANAGER_H