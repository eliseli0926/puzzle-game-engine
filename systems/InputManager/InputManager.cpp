//
// Created by Elise Li on 2026/5/29.
//

#include "InputManager.h"
#include "raylib.h"

void InputManager::Update()
{
    this->moveLeft = IsKeyDown(KEY_LEFT);
    this->moveRight = IsKeyDown(KEY_RIGHT);
}