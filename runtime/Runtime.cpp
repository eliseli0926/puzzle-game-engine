//
// Created by Elise Li on 2026/5/28.
//

#include "Runtime.h"
#include "raylib.h"
#include "game/Game.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Renderer/Renderer.h"
#include "systems/Collision/CollisionSystem.h"

int Runtime::run(int windowWidth, int windowHeight, const std::string& windowTitle)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(windowWidth, windowHeight, windowTitle.c_str());
    SetTargetFPS(60);

    InputManager inputManager;
    CollisionSystem collisionSystem;
    Game game;
    game.onStart();

    while (!WindowShouldClose())
    {
        inputManager.Update();
        game.Update(inputManager);
        auto collisions = collisionSystem.detect(game);
        collisionSystem.resolve(game, collisions);
        Renderer::DrawFrame(game);
    }

    CloseWindow();
    return 0;
}