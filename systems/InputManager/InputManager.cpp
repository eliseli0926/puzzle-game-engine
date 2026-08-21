//
// Created by Elise Li on 2026/5/29.
//

#include "InputManager.h"
#include "raylib.h"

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
    this->showInteraction = IsKeyPressed(KEY_N);
    this->showInventory = IsKeyPressed(KEY_I);
    this->showGrid = IsKeyPressed(KEY_G);
    this->showGridBounds = IsKeyPressed(KEY_B);
    this->showInstructions = IsKeyPressed(KEY_TAB);

    this->mouseLeftClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    this->enterPressed = IsKeyPressed(KEY_SPACE);
    auto mousePos = GetMousePosition();
    this->mouseScreenX = (int)mousePos.x;
    this->mouseScreenY = (int)mousePos.y;

    this->speedup = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    this->mouseLeftDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    this->mouseLeftReleased = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}