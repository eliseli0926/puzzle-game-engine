//
// Created by Elise Li on 2026/8/20.
//

#include "SlidingPuzzleSystem.h"
#include "game/Game.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Renderer/Renderer.h"
#include <algorithm>

//test push

Rectangle SlidingPuzzleSystem::GetPanelRect()
{
    float windowWidthPx = static_cast<float>(GetScreenWidth());
    float windowHeightPx = static_cast<float>(GetScreenHeight());
    return Rectangle{
        windowWidthPx / 2.0f - kPanelSizePx / 2.0f,
        windowHeightPx / 2.0f - kPanelSizePx / 2.0f,
        kPanelSizePx, kPanelSizePx
    };
}

Rectangle SlidingPuzzleSystem::GetCellRect(int index)
{
    Rectangle panel = GetPanelRect();
    int row = index / 3;
    int col = index % 3;
    return Rectangle{
        panel.x + col * kCellSizePx + kCellInsetPx,
        panel.y + row * kCellSizePx + kCellInsetPx,
        kCellSizePx, kCellSizePx
    };
}

void SlidingPuzzleSystem::update(Game& game, InputManager& inputManager)
{
    if (active)
    {
        drag(game, inputManager);
        return;
    }

    Entity* nearbyEntity = game.interactionSystem.nearbyEntity;
    if (nearbyEntity && inputManager.mouseLeftClicked && nearbyEntity->type == ENTITY_TYPE_MANHOLE_COVER_1)
    {
        Vector2 mouseScreenPos{ static_cast<float>(inputManager.mouseScreenX), static_cast<float>(inputManager.mouseScreenY) };
        bool hit = Renderer::IsMouseOverWorldRect(mouseScreenPos,
            nearbyEntity->x + nearbyEntity->iX, nearbyEntity->y + nearbyEntity->iY,
            nearbyEntity->iWidth / 2, nearbyEntity->iHeight / 2,
            game.player, game.camera);
        if (hit) open();
    }
}

void SlidingPuzzleSystem::open()
{
    active = true;
    draggedIndex = -1;
    for (int i = 0; i < kGridSize - 1; ++i) grid[i] = i;
    grid[kGridSize - 1] = kEmptyTile;
    emptyIndex = kGridSize - 1;
    shuffle();
}

void SlidingPuzzleSystem::shuffle()
{
    constexpr int kShuffleMoves = 150;
    for (int i = 0; i < kShuffleMoves; ++i)
    {
        int neighbors[4];
        int count = 0;
        int row = emptyIndex / 3;
        int col = emptyIndex % 3;
        if (row > 0) neighbors[count++] = emptyIndex - 3;
        if (row < 2) neighbors[count++] = emptyIndex + 3;
        if (col > 0) neighbors[count++] = emptyIndex - 1;
        if (col < 2) neighbors[count++] = emptyIndex + 1;
        int swapIndex = neighbors[GetRandomValue(0, count - 1)];
        std::swap(grid[emptyIndex], grid[swapIndex]);
        emptyIndex = swapIndex;
    }
}

void SlidingPuzzleSystem::drag(Game& game, InputManager& inputManager)
{
    Vector2 mouseScreenPos{ static_cast<float>(inputManager.mouseScreenX), static_cast<float>(inputManager.mouseScreenY) };

    if (draggedIndex == -1)
    {
        if (!inputManager.mouseLeftClicked) return;

        int emptyRow = emptyIndex / 3;
        int emptyCol = emptyIndex % 3;
        int neighbors[4];
        int count = 0;
        if (emptyRow > 0) neighbors[count++] = emptyIndex - 3;
        if (emptyRow < 2) neighbors[count++] = emptyIndex + 3;
        if (emptyCol > 0) neighbors[count++] = emptyIndex - 1;
        if (emptyCol < 2) neighbors[count++] = emptyIndex + 1;

        for (int i = 0; i < count; ++i)
        {
            Rectangle cell = GetCellRect(neighbors[i]);
            bool onTile = mouseScreenPos.x >= cell.x && mouseScreenPos.x <= cell.x + cell.width
                       && mouseScreenPos.y >= cell.y && mouseScreenPos.y <= cell.y + cell.height;
            if (onTile)
            {
                draggedIndex = neighbors[i];
                draggedRect = cell;
                dragStartMousePos = mouseScreenPos;
                return;
            }
        }
        return;
    }

    Rectangle homeCell = GetCellRect(draggedIndex);
    Rectangle emptyCell = GetCellRect(emptyIndex);

    if (inputManager.mouseLeftDown)
    {
        float t = (homeCell.x != emptyCell.x)
            ? (mouseScreenPos.x - dragStartMousePos.x) / (emptyCell.x - homeCell.x)
            : (mouseScreenPos.y - dragStartMousePos.y) / (emptyCell.y - homeCell.y);
        t = std::clamp(t, 0.0f, 1.0f);
        draggedRect.x = homeCell.x + (emptyCell.x - homeCell.x) * t;
        draggedRect.y = homeCell.y + (emptyCell.y - homeCell.y) * t;
    }
    else if (inputManager.mouseLeftReleased)
    {
        float dxHome = draggedRect.x - homeCell.x, dyHome = draggedRect.y - homeCell.y;
        float dxEmpty = draggedRect.x - emptyCell.x, dyEmpty = draggedRect.y - emptyCell.y;
        if (dxEmpty * dxEmpty + dyEmpty * dyEmpty < dxHome * dxHome + dyHome * dyHome)
        {
            std::swap(grid[draggedIndex], grid[emptyIndex]);
            emptyIndex = draggedIndex;
        }
        draggedIndex = -1;
    }
}