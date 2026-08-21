//
// Created by Elise Li on 2026/8/20.
//

#ifndef PUZZLE_GAME_ENGINE_SLIDINGPUZZLESYSTEM_H
#define PUZZLE_GAME_ENGINE_SLIDINGPUZZLESYSTEM_H
#include "raylib.h"

struct Game;
struct InputManager;

struct SlidingPuzzleSystem
{
    static constexpr int kGridSize = 9;
    static constexpr int kEmptyTile = -1;
    static constexpr float kPanelSizePx = 480.0f;
    static constexpr float kCellSizePx = 150.0f;
    static constexpr float kCellInsetPx = 18.0f;

    bool active = false;
    int grid[kGridSize] = {};
    int emptyIndex = kGridSize - 1;
    int draggedIndex = -1;
    Rectangle draggedRect{};
    Vector2 dragStartMousePos{};

    void update(Game& game, InputManager& inputManager);
    static Rectangle GetPanelRect();
    static Rectangle GetCellRect(int index);

private:
    void open();
    void shuffle();
    void drag(Game& game, InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_SLIDINGPUZZLESYSTEM_H