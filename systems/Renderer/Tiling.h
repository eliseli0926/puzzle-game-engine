//
// Created by Elise Li on 2026/8/11.
//

#ifndef PUZZLE_GAME_ENGINE_TILING_H
#define PUZZLE_GAME_ENGINE_TILING_H
#include "Game.h"


struct Tiling
{
    static void DrawSidewalk(Game *game);
    static void DrawBrickRoad(Game *game, float centerX, float centerY, float width, float height);
    static void DrawAsphaltRoad(Game *game, float centerX, float centerY, float width, float height);
};


#endif //PUZZLE_GAME_ENGINE_TILING_H