//
// Created by Elise Li on 2026/5/28.
//

#ifndef PUZZLE_GAME_ENGINE_RUNTIME_H
#define PUZZLE_GAME_ENGINE_RUNTIME_H
#include <string>
#include "raylib.h"


struct Runtime
{
    int run(int windowWidth, int windowHeight, const std::string& windowTitle);
};


#endif //PUZZLE_GAME_ENGINE_RUNTIME_H