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

void Tiling::DrawBrickRoad(Game* game, float centerX, float centerY, float width, float height)
{
    Sprite* roadSprite = game->spriteManager.getSprite(game->brickRoadSpriteId);
    const float pxPerUnit = Renderer::PxPerGameUnit();

    constexpr float tileWorldSize = 0.1f;
    const float tilePx = tileWorldSize * pxPerUnit;

    for (float wy = centerY-height/2; wy < centerY+height/2; wy += tileWorldSize)
    {
        for (float wx = centerX-width/2; wx < centerX+width/2; wx += tileWorldSize)
        {
            Vector2 screenPos = Renderer::WorldToScreen(wx, wy, game->player, game->camera);
            DrawTile(roadSprite, screenPos, tilePx, tilePx);
        }
    }
}

void Tiling::DrawAsphaltRoad(Game* game, float centerX, float centerY, float width, float height)
{
    Sprite* roadSprite = game->spriteManager.getSprite(game->asphaltRoadSpriteId);
    const float pxPerUnit = Renderer::PxPerGameUnit();

    constexpr float tileWorldSize = 0.1f;
    const float tilePx = tileWorldSize * pxPerUnit;

    for (float wy = centerY-height/2; wy < centerY+height/2; wy += tileWorldSize)
    {
        for (float wx = centerX-width/2; wx < centerY+width/2; wx += tileWorldSize)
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
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_13, ENTITY_TYPE_HOUSE_14, ENTITY_TYPE_HOUSE_15, ENTITY_TYPE_HOUSE_16, ENTITY_TYPE_HOUSE_17 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_11, ENTITY_TYPE_HOUSE_12 }, middle, leftCorner, rightCorner);
    DrawSidewalkRow(game, { ENTITY_TYPE_HOUSE_6, ENTITY_TYPE_HOUSE_7, ENTITY_TYPE_HOUSE_8, ENTITY_TYPE_HOUSE_9, ENTITY_TYPE_HOUSE_10 }, middle, leftCorner, rightCorner);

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
