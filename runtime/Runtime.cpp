//
// Created by Elise Li on 2026/5/28.
//

#include "Runtime.h"
#include "raylib.h"
#include "game/Game.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Renderer/Renderer.h"

int Runtime::run(int windowWidth, int windowHeight, const std::string& windowTitle)
{
    InitWindow(windowWidth, windowHeight, windowTitle.c_str());
    SetTargetFPS(60);

    InputManager inputManager;
    Game game;
    game.onStart();

    while (!WindowShouldClose())
    {
        inputManager.Update();
        game.Update(inputManager);
        game.Update();
        Renderer::DrawFrame(game);
    }

    CloseWindow();
    return 0;
}