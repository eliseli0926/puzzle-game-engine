//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_GAME_H
#define PUZZLE_GAME_ENGINE_GAME_H
#include <vector>
#include "world/Entity.h"
#include "world/MyCamera.h"
#include "systems/InputManager/InputManager.h"

struct Game
{
    std::vector<Entity> entities;
    MyCamera camera;
    Entity player { .width = 0.2f,  .height = 0.2f,  .speed = 0.5f, .color = blue };
    Entity innerBorder { .width = 1.0f,  .height = 1.0f, .color = rayWhite };
    Entity outerBorder { .width = 1.1f,  .height = 1.1f, .color = blue };

    void onStart();
    void Update();
    void Update(InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_GAME_H