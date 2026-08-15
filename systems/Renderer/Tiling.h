//
// Created by Elise Li on 2026/8/11.
//

#ifndef PUZZLE_GAME_ENGINE_TILING_H
#define PUZZLE_GAME_ENGINE_TILING_H
#include "Game.h"
#include "Animation/Sprite.h"
#include <vector>
#include <initializer_list>


struct Tiling
{
    static void DrawSidewalk(Game *game);
    static std::vector<int> CellRange(int fromCellId, int toCellId);
    static std::vector<int> Cells(std::initializer_list<std::vector<int>> cellGroups);
    static void DrawGround(Game *game, const std::vector<int>& cellIds, SpriteId spriteId);
    static void DrawGroundFillRemaining(Game *game, const std::vector<int>& excludeCellIds, SpriteId spriteId);
    static void DrawGridOverlay(Game *game);
    static void DrawGridBounds(Game *game);
    static void LoadTiling(Game *game);
};


#endif //PUZZLE_GAME_ENGINE_TILING_H