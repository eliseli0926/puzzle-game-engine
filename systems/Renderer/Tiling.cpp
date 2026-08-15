//
// Created by Elise Li on 2026/8/11.
//

#include "Tiling.h"
#include "Renderer.h"
#include "raylib.h"
#include <vector>
#include <cmath>
#include <unordered_set>

static void DrawTile(Sprite* sprite, Vector2 screenPos, float widthPx, float heightPx)
{
    Rectangle srcRect = sprite->GetSourceRect(0);
    DrawTexturePro(sprite->texture2D, srcRect,
        Rectangle{ screenPos.x - widthPx / 2, screenPos.y - heightPx / 2, widthPx, heightPx },{}, 0, WHITE);
}

static constexpr float kGridCellSize = 0.2f;
static constexpr float kGridMinX = -14.0f;
static constexpr float kGridMinY = -6.0f;
static constexpr int kGridCols = 100;
static constexpr int kGridRows = 60;
static constexpr float kGridOverlayRadius = 3.0f;

static Rectangle CellWorldRect(int cellId)
{
    int col = cellId % kGridCols;
    int row = cellId / kGridCols;
    return Rectangle{ kGridMinX + col * kGridCellSize, kGridMinY + row * kGridCellSize, kGridCellSize, kGridCellSize };
}

void Tiling::DrawGround(Game* game, const std::vector<int>& cellIds, SpriteId spriteId)
{
    Sprite* roadSprite = game->spriteManager.getSprite(spriteId);
    for (int cellId : cellIds)
    {
        Rectangle rect = CellWorldRect(cellId);
        const float pxPerUnit = Renderer::PxPerGameUnit();
        Vector2 screenPos = Renderer::WorldToScreen(rect.x + kGridCellSize / 2, rect.y + kGridCellSize / 2, game->player, game->camera);
        DrawTile(roadSprite, screenPos, 0.2f*pxPerUnit, 0.2f*pxPerUnit);
    }
}

std::vector<int> Tiling::CellRange(int fromCellId, int toCellId)
{
    std::vector<int> cellIds;
    for (int cellId = fromCellId; cellId <= toCellId; cellId++) cellIds.push_back(cellId);
    return cellIds;
}

std::vector<int> Tiling::Cells(std::initializer_list<std::vector<int>> cellGroups)
{
    std::vector<int> merged;
    for (const auto& group : cellGroups) merged.insert(merged.end(), group.begin(), group.end());
    return merged;
}

void Tiling::DrawGroundFillRemaining(Game* game, const std::vector<int>& excludeCellIds, SpriteId spriteId)
{
    std::unordered_set<int> exclude(excludeCellIds.begin(), excludeCellIds.end());
    std::vector<int> remaining;
    remaining.reserve(kGridCols * kGridRows);
    for (int cellId = 0; cellId < kGridCols * kGridRows; cellId++)
        if (!exclude.count(cellId)) remaining.push_back(cellId);
    DrawGround(game, remaining, spriteId);
}

void Tiling::DrawGridOverlay(Game* game)
{
    const float pxPerUnit = Renderer::PxPerGameUnit();
    const float cellPx = kGridCellSize * pxPerUnit;

    const float centerX = game->camera.latch ? game->player.x : game->camera.x;
    const float centerY = game->camera.latch ? game->player.y : game->camera.y;

    int colMin = std::max(0, static_cast<int>(std::floor((centerX - kGridOverlayRadius - kGridMinX) / kGridCellSize)));
    int colMax = std::min(kGridCols - 1, static_cast<int>(std::ceil((centerX + kGridOverlayRadius - kGridMinX) / kGridCellSize)));
    int rowMin = std::max(0, static_cast<int>(std::floor((centerY - kGridOverlayRadius - kGridMinY) / kGridCellSize)));
    int rowMax = std::min(kGridRows - 1, static_cast<int>(std::ceil((centerY + kGridOverlayRadius - kGridMinY) / kGridCellSize)));

    const Color gridColor = Color{ 0, 200, 0, 180 };

    for (int row = rowMin; row <= rowMax; row++)
    {
        for (int col = colMin; col <= colMax; col++)
        {
            float cellCenterX = kGridMinX + (col + 0.5f) * kGridCellSize;
            float cellCenterY = kGridMinY + (row + 0.5f) * kGridCellSize;
            if (std::hypot(cellCenterX - centerX, cellCenterY - centerY) > kGridOverlayRadius) continue;

            int cellId = row * kGridCols + col;
            Vector2 screenPos = Renderer::WorldToScreen(cellCenterX, cellCenterY, game->player, game->camera);
            Rectangle rect{ screenPos.x - cellPx / 2, screenPos.y - cellPx / 2, cellPx, cellPx };
            DrawRectangleLinesEx(rect, 1.0f, gridColor);
            DrawText(TextFormat("%d", cellId), static_cast<int>(rect.x + 8), static_cast<int>(rect.y + 8), 30, gridColor);
        }
    }
}

void Tiling::DrawGridBounds(Game* game)
{
    const float maxX = kGridMinX + kGridCols * kGridCellSize;
    const float maxY = kGridMinY + kGridRows * kGridCellSize;

    Vector2 minCornerScreen = Renderer::WorldToScreen(kGridMinX, kGridMinY, game->player, game->camera);
    Vector2 maxCornerScreen = Renderer::WorldToScreen(maxX, maxY, game->player, game->camera);

    const float left = std::min(minCornerScreen.x, maxCornerScreen.x);
    const float right = std::max(minCornerScreen.x, maxCornerScreen.x);
    const float top = std::min(minCornerScreen.y, maxCornerScreen.y);
    const float bottom = std::max(minCornerScreen.y, maxCornerScreen.y);

    const Color boundsColor = ORANGE;
    DrawRectangleLinesEx(Rectangle{ left, top, right - left, bottom - top }, 2.0f, boundsColor);
}

static void DrawSidewalkRow(Game* game, const std::vector<EntityType>& rowTypes, Sprite* middle, Sprite* leftCorner, Sprite* rightCorner)
{
    constexpr float tileWorldWidth = 0.9f;
    constexpr float tileWorldHeight = 0.6f;
    constexpr float sidewalkYOffset = 0.38f;
    float pxPerUnit = Renderer::PxPerGameUnit();
    float widthPx = tileWorldWidth * pxPerUnit;
    float heightPx = tileWorldHeight * pxPerUnit;

    for (size_t i = 0; i < rowTypes.size(); i++)
    {
        Entity* house = game->findEntityByType(rowTypes[i]);
        if (!house) continue;
        Sprite* sprite = middle;
        if (i == 0) sprite = leftCorner;
        else if (i == rowTypes.size() - 1) sprite = rightCorner;

        Vector2 screenPos = Renderer::WorldToScreen(house->x, house->y - sidewalkYOffset, game->player, game->camera);
        DrawTile(sprite, screenPos, widthPx, heightPx);
    }
}

void Tiling::DrawSidewalk(Game* game)
{
    Sprite* middle = game->spriteManager.getSprite(game->sidewalkMiddleSpriteId);
    Sprite* leftCorner = game->spriteManager.getSprite(game->sidewalkLeftCornerSpriteId);
    Sprite* rightCorner = game->spriteManager.getSprite(game->sidewalkRightCornerSpriteId);

    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_18, ENTITY_TYPE_HOUSE_19 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_13, ENTITY_TYPE_HOUSE_14, ENTITY_TYPE_HOUSE_15, ENTITY_TYPE_HOUSE_16, ENTITY_TYPE_HOUSE_17 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_11, ENTITY_TYPE_HOUSE_12 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_6, ENTITY_TYPE_HOUSE_7, ENTITY_TYPE_HOUSE_8, ENTITY_TYPE_HOUSE_9, ENTITY_TYPE_HOUSE_10 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_1, ENTITY_TYPE_HOUSE_2, ENTITY_TYPE_HOUSE_3, ENTITY_TYPE_HOUSE_4, ENTITY_TYPE_HOUSE_5 }, middle, leftCorner, rightCorner);

    if (Entity* church = game->findEntityByType(ENTITY_TYPE_CHURCH))
    {
        constexpr float tileWorldWidth = 0.9f;
        constexpr float tileWorldHeight = 0.6f;
        constexpr float sidewalkYOffset = 0.53f;
        float pxPerUnit = Renderer::PxPerGameUnit();
        float widthPx = tileWorldWidth * pxPerUnit;
        float heightPx = tileWorldHeight * pxPerUnit;
        Vector2 screenPosMiddle = Renderer::WorldToScreen(church->x, church->y - sidewalkYOffset, game->player, game->camera);
        Vector2 screenPosLeft = Renderer::WorldToScreen(church->x-0.2f, church->y - sidewalkYOffset, game->player, game->camera);
        Vector2 screenPosRight = Renderer::WorldToScreen(church->x+0.2f, church->y - sidewalkYOffset, game->player, game->camera);
        DrawTile(middle, screenPosMiddle, widthPx, heightPx);
        DrawTile(leftCorner, screenPosLeft, widthPx, heightPx);
        DrawTile(rightCorner, screenPosRight, widthPx, heightPx);
    }

    if (Entity* school = game->findEntityByType(ENTITY_TYPE_SCHOOL))
    {
        constexpr float tileWorldWidth = 0.9f;
        constexpr float tileWorldHeight = 0.6f;
        constexpr float sidewalkYOffset = 0.57f;
        float pxPerUnit = Renderer::PxPerGameUnit();
        float widthPx = tileWorldWidth * pxPerUnit;
        float heightPx = tileWorldHeight * pxPerUnit;
        Vector2 screenPosMiddle1 = Renderer::WorldToScreen(school->x-0.2f, school->y - sidewalkYOffset, game->player, game->camera);
        Vector2 screenPosMiddle2 = Renderer::WorldToScreen(school->x+0.2f, school->y - sidewalkYOffset, game->player, game->camera);
        Vector2 screenPosLeft = Renderer::WorldToScreen(school->x-0.55f, school->y - sidewalkYOffset, game->player, game->camera);
        Vector2 screenPosRight = Renderer::WorldToScreen(school->x+0.55f, school->y - sidewalkYOffset, game->player, game->camera);
        DrawTile(middle, screenPosMiddle1, widthPx, heightPx);
        DrawTile(middle, screenPosMiddle2, widthPx, heightPx);
        DrawTile(leftCorner, screenPosLeft, widthPx, heightPx);
        DrawTile(rightCorner, screenPosRight, widthPx, heightPx);
    }
}
