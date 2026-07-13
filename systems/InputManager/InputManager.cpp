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
}