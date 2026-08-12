//
// Created by Elise Li on 2026/8/11.
//

#include "Tiling.h"
#include "Renderer.h"
#include "raylib.h"
#include "Animation/Sprite.h"
#include <vector>

static void DrawTile(Sprite* sprite, Vector2 screenPos, float widthPx, float heightPx)
{
    Rectangle srcRect = sprite->GetSourceRect(0);
    DrawTexturePro(sprite->texture2D, srcRect,
        Rectangle{ screenPos.x - widthPx / 2, screenPos.y - heightPx / 2, widthPx, heightPx },{}, 0, WHITE);
}

void Tiling::DrawRoad(Game* game)
{
    Sprite* roadSprite = game->spriteManager.getSprite(game->roadBlockSpriteId);
    float pxPerUnit = Renderer::PxPerGameUnit();

    constexpr float tileWorldSize = 0.1f;
    constexpr float halfCoverage = 4.0f;
    float tilePx = tileWorldSize * pxPerUnit;

    for (float wy = -halfCoverage; wy < halfCoverage; wy += tileWorldSize)
    {
        for (float wx = -halfCoverage; wx < halfCoverage; wx += tileWorldSize)
        {
            Vector2 screenPos = Renderer::WorldToScreen(wx, wy, game->player, game->camera);
            DrawTile(roadSprite, screenPos, tilePx, tilePx);
        }
    }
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
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_13, ENTITY_TYPE_HOUSE_14, ENTITY_TYPE_HOUSE_15, ENTITY_TYPE_HOUSE_16, ENTITY_TYPE_HOUSE_17 },
                     middle, leftCorner, rightCorner);

    if (Entity* church = game->findEntityByType(ENTITY_TYPE_CHURCH))
    {
        constexpr float tileWorldWidth = 0.9f;
        constexpr float tileWorldHeight = 0.6f;
        constexpr float sidewalkYOffset = 0.55f;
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
}
