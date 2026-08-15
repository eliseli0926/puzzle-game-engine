//
// Created by Elise Li on 2026/8/11.
//

#ifndef PUZZLE_GAME_ENGINE_TILING_H
#define PUZZLE_GAME_ENGINE_TILING_H
#include "Game.h"
#include <vector>


struct Tiling
{
    static void DrawSidewalk(Game *game);
    static std::vector<int> CellRange(int fromCellId, int toCellId);
    static void DrawBrickRoad(Game *game, const std::vector<int>& cellIds);
    static void DrawAsphaltRoad(Game *game, const std::vector<int>& cellIds);
    static void DrawGridOverlay(Game *game);
    static void DrawGridBounds(Game *game);
    static void LoadTiling(Game *game);
};


#endif //PUZZLE_GAME_ENGINE_TILING_H