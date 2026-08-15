//
// Created by Elise Li on 2026/5/29.
//

#include "InputManager.h"
#include "raylib.h"
#include <algorithm>

void InputManager::Update()
{
    this->moveLeft = IsKeyDown(KEY_LEFT);
    this->moveRight = IsKeyDown(KEY_RIGHT);
    this->moveUp = IsKeyDown(KEY_UP);
    this->moveDown = IsKeyDown(KEY_DOWN);

    this->cameraUp = IsKeyDown(KEY_W);
    this->cameraDown = IsKeyDown(KEY_S);
    this->cameraRight = IsKeyDown(KEY_D);
    this->cameraLeft = IsKeyDown(KEY_A);
    this->cameraLatch = IsKeyPressed(KEY_L);
    this->showCollider = IsKeyPressed(KEY_C);
    this->showInventory = IsKeyPressed(KEY_I);
    this->showGrid = IsKeyPressed(KEY_G);
    this->showGridBounds = IsKeyPressed(KEY_B);

    this->mouseLeftClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    auto mousePos = GetMousePosition();
    this->mouseScreenX = (int)mousePos.x;
    this->mouseScreenY = (int)mousePos.y;

    this->speedup = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
}

bool InputManager::isMouseOnEntity(Entity entity) const
{
    if (!mouseLeftClicked) return false;
    double windowWidthPx = GetScreenWidth();
    double windowHeightPx = GetScreenHeight();
    double pxPerGameUnit = std::min(windowWidthPx, windowHeightPx) / 2;
    double mouseWorldX = (mouseScreenX - windowWidthPx / 2) / pxPerGameUnit;
    double mouseWorldY = -((mouseScreenY - windowHeightPx / 2) / pxPerGameUnit);
    float hw = entity.width / 2;
    float hh = entity.height / 2;
    return mouseWorldX >= entity.x - hw && mouseWorldX <= entity.x + hw && mouseWorldY >= entity.y - hh && mouseWorldY <= entity.y + hh;
}