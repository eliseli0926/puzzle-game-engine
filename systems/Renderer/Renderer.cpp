//
// Created by Elise Li on 2026/5/29.
//

#include "Renderer.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include "Animation/Sprite.h"
#include "Tiling.h"
#include "CharMapping.h"

static float windowWidthPx;
static float windowHeightPx;
static float pxPerGameUnit;

Vector2 Renderer::WorldToScreen(float worldX, float worldY, Entity& player, MyCamera& camera)
{
    double originXPx = windowWidthPx / 2;
    double originYPx = windowHeightPx / 2;
    if (camera.latch)
        return Vector2{ static_cast<float>(originXPx + (worldX - player.x) * pxPerGameUnit),
                         static_cast<float>(originYPx - (worldY - player.y) * pxPerGameUnit) };
    return Vector2{ static_cast<float>(originXPx + (worldX - camera.x) * pxPerGameUnit),
                     static_cast<float>(originYPx - (worldY - camera.y) * pxPerGameUnit) };
}

Vector2 Renderer::ScreenToWorld(Vector2 screenPos, Entity& player, MyCamera& camera)
{
    double originXPx = windowWidthPx / 2;
    double originYPx = windowHeightPx / 2;
    float refX = camera.latch ? player.x : camera.x;
    float refY = camera.latch ? player.y : camera.y;
    return Vector2{ static_cast<float>(refX + (screenPos.x - originXPx) / pxPerGameUnit),
                     static_cast<float>(refY - (screenPos.y - originYPx) / pxPerGameUnit) };
}

bool Renderer::IsMouseOverWorldRect(Vector2 mouseScreenPos, float worldX, float worldY, float halfWidth, float halfHeight, Entity& player, MyCamera& camera)
{
    Vector2 mouseWorld = ScreenToWorld(mouseScreenPos, player, camera);
    return mouseWorld.x >= worldX - halfWidth && mouseWorld.x <= worldX + halfWidth
        && mouseWorld.y >= worldY - halfHeight && mouseWorld.y <= worldY + halfHeight;
}

float Renderer::PxPerGameUnit()
{
    return pxPerGameUnit;
}

void Renderer::DrawGameObject(Entity& entity, Entity& player, MyCamera& camera, bool showCollider, bool showInteraction, Game& game)
{
    Vector2 screenPos = WorldToScreen(entity.x, entity.y, player, camera);
    double objXPx = screenPos.x;
    double objYPx = screenPos.y;

    double objWidthPx = entity.width * pxPerGameUnit;
    double objHeightPx = entity.height * pxPerGameUnit;
    Color c = {entity.color.r, entity.color.g, entity.color.b, entity.color.a};

    Sprite* sprite = entity.spriteId == 0 ? nullptr : game.spriteManager.getSprite(entity.spriteId);

    if (sprite)
    {
        uint16_t frameIndex = 0;
        if (entity.animationData.animationTypeId != INVALID_ANIMATION_TYPE_ID)
        {
            AnimationType* animation = game.animationSystem.getAnimation(entity.animationData.animationTypeId);
            frameIndex = animation->getCurrentFrameIndex(entity.animationData.progress);
        }
        Rectangle srcRect = sprite->GetSourceRect(frameIndex);
        DrawTexturePro(sprite->texture2D, srcRect, Rectangle{
                           static_cast<float>(objXPx - objWidthPx / 2),
                           static_cast<float>(objYPx - objHeightPx / 2),
                           static_cast<float>(objWidthPx),
                           static_cast<float>(objHeightPx)
                       },
                       {},
                       0,
                       WHITE);
    } else
    {
        DrawRectangle(static_cast<int>(std::round(objXPx - objWidthPx / 2)),
                  static_cast<int>(std::round(objYPx - objHeightPx / 2)),
                  static_cast<int>(std::round(objWidthPx)),
                  static_cast<int>(std::round(objHeightPx)),
                  c);
    }

    if (entity.type >= ENTITY_TYPE_HOUSE_1 && entity.type <= ENTITY_TYPE_HOUSE_18)
    {
        constexpr float charWorldSize = 0.05f;
        constexpr float charWorldGap = 0.018f;
        constexpr float houseNumWorldOffsetX = 0.033f;
        constexpr float houseNumWorldOffsetY = 0.19f;
        float charSizePx = charWorldSize * pxPerGameUnit;
        float charGapPx = charWorldGap * pxPerGameUnit;

        int houseNum = entity.type - ENTITY_TYPE_HOUSE_1 + 1;
        std::string numText = (houseNum < 10 ? "0" : "") + std::to_string(houseNum);

        Vector2 numScreenPos = WorldToScreen(entity.x - houseNumWorldOffsetX, entity.y - houseNumWorldOffsetY, player, camera);
        Sprite* charsSprite = game.spriteManager.getSprite(game.charsSpriteSheetId);
        CharMapping::DrawText(*charsSprite, numText, numScreenPos.x, numScreenPos.y, charSizePx, charGapPx);
    }

    if (showCollider)
    {
        double cXPx = objXPx + entity.cX * pxPerGameUnit;
        double cYPx = objYPx - entity.cY * pxPerGameUnit;
        double cWidthPx  = entity.cWidth  * pxPerGameUnit;
        double cHeightPx = entity.cHeight * pxPerGameUnit;
        Rectangle rect = {
            static_cast<float>(std::round(cXPx - cWidthPx  / 2)),
            static_cast<float>(std::round(cYPx - cHeightPx / 2)),
            static_cast<float>(std::round(cWidthPx)),
            static_cast<float>(std::round(cHeightPx))
        };
        DrawRectangleLinesEx(rect, 2.0f, RED);
    }

    if (showInteraction && entity.iWidth != 0 && entity.iHeight != 0)
    {
        double iXPx = objXPx + entity.iX * pxPerGameUnit;
        double iYPx = objYPx - entity.iY * pxPerGameUnit;
        double iWidthPx  = entity.iWidth  * pxPerGameUnit;
        double iHeightPx = entity.iHeight * pxPerGameUnit;
        Rectangle rect = {
            static_cast<float>(std::round(iXPx - iWidthPx  / 2)),
            static_cast<float>(std::round(iYPx - iHeightPx / 2)),
            static_cast<float>(std::round(iWidthPx)),
            static_cast<float>(std::round(iHeightPx))
        };
        DrawRectangleLinesEx(rect, 2.0f, GREEN);
    }
}

void Renderer::DrawFrame(Game& game)
{
    windowWidthPx = static_cast<float>(GetScreenWidth());
    windowHeightPx = static_cast<float>(GetScreenHeight());
    pxPerGameUnit = std::min(windowWidthPx, windowHeightPx) / 2 * game.kZoom;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    if (game.camera.latch)
    {
        game.camera.x = game.player.x;
        game.camera.y = game.player.y;
    }

    Tiling::LoadTiling(&game);

    std::vector<Entity*> drawOrder;
    drawOrder.reserve(game.entities.size() + 1);
    for (auto& e : game.entities) drawOrder.push_back(&e);
    drawOrder.push_back(&game.player);
    std::sort(drawOrder.begin(), drawOrder.end(), [](Entity* a, Entity* b) { return a->y > b->y; });

    for (auto* e : drawOrder) DrawGameObject(*e, game.player, game.camera, game.showCollider, game.showInteraction, game);

    Sprite* charsSprite = game.spriteManager.getSprite(game.charsSpriteSheetId);
    Entity* nearbyEntity = game.interactionSystem.nearbyEntity;

    if (nearbyEntity && !game.dialogueSystem.active)
    {
        if (nearbyEntity->type >= ENTITY_TYPE_HOUSE_1 && nearbyEntity->type <= ENTITY_TYPE_HOUSE_18)
        {
            game.interactionSystem.showKnockPrompt(game);
        }
        if (nearbyEntity->type == ENTITY_TYPE_MANHOLE_COVER_1)
        {
            game.interactionSystem.showManholeCoverPrompt(game);
        }
    }

    if (game.dialogueSystem.active)
    {
        constexpr float boxMarginPx = 120.0f;
        constexpr float boxHeightPx = 120.0f;
        constexpr float boxPaddingPx = 50.0f;
        constexpr float dialogueCharSizePx = 28.0f;
        constexpr float dialogueCharGapPx = 10.0f;

        float boxWidthPx = windowWidthPx - boxMarginPx * 2;
        float boxX = boxMarginPx;
        float boxY = windowHeightPx - boxHeightPx - boxMarginPx;
        Sprite* frameSprite = game.spriteManager.getSprite(game.frameSpriteId);
        Rectangle frameSrcRect = frameSprite->GetSourceRect(0);
        DrawTexturePro(frameSprite->texture2D, frameSrcRect,Rectangle{ boxX, boxY, boxWidthPx, boxHeightPx },{}, 0, WHITE);
        CharMapping::DrawText(*charsSprite, game.dialogueSystem.text, boxX + boxPaddingPx, boxY + boxHeightPx / 2 - dialogueCharSizePx / 2, dialogueCharSizePx, dialogueCharGapPx);
    }

    if (game.slidingPuzzleSystem.active)
    {
        Rectangle panelRect = SlidingPuzzleSystem::GetPanelRect();
        Sprite* frameSprite = game.spriteManager.getSprite(game.frameSpriteId);
        Rectangle frameSrcRect = frameSprite->GetSourceRect(0);
        DrawTexturePro(frameSprite->texture2D, frameSrcRect, panelRect, {}, 0, WHITE);

        Sprite* tilesSprite = game.spriteManager.getSprite(game.manholeCoverMaxSpriteId);
        for (int i = 0; i < SlidingPuzzleSystem::kGridSize; ++i)
        {
            int tile = game.slidingPuzzleSystem.grid[i];
            if (tile == SlidingPuzzleSystem::kEmptyTile) continue;

            Rectangle destRect = (i == game.slidingPuzzleSystem.draggedIndex)
                ? game.slidingPuzzleSystem.draggedRect
                : SlidingPuzzleSystem::GetCellRect(i);
            Rectangle tileSrcRect = tilesSprite->GetSourceRect(static_cast<uint16_t>(tile));
            DrawTexturePro(tilesSprite->texture2D, tileSrcRect, destRect, {}, 0, WHITE);
        }
    }

    if (game.showInventory)
    {
        Sprite* inventory = game.spriteManager.getSprite(game.inventorySpriteId);
        Rectangle srcRect = inventory->GetSourceRect(0);
        constexpr float panelSizePx = 300.0f;
        DrawTexturePro(inventory->texture2D, srcRect, Rectangle{
                           windowWidthPx / 2.0f - 200.0f,
                           windowHeightPx / 2.0f - 350.0f,
                           1.0f * pxPerGameUnit,
                           0.5f * pxPerGameUnit,
                       },
                       {}, 0, WHITE);
    }

    if (game.showGrid) Tiling::DrawGridOverlay(&game);
    if (game.showGridBounds) Tiling::DrawGridBounds(&game);
    if (game.showInstructions)
    {
        constexpr int lineH = 20, fontSize = 16, numLines = 10;
        const int hx = 10;
        const int hy = static_cast<int>(windowHeightPx) - 10 - fontSize - lineH * (numLines - 1);
        const Color dim = DARKGRAY;
        DrawText(TextFormat("FPS: %.3f", 1.0f / GetFrameTime()), hx, hy, fontSize, dim);
        DrawText("Arrow keys: move player", hx, hy + lineH, fontSize, dim);
        DrawText("Shift: speedup", hx, hy + lineH * 2, fontSize, dim);
        DrawText("WASD: move camera", hx, hy + lineH * 3, fontSize, dim);
        DrawText("L: latch / unlatch camera", hx, hy + lineH * 4, fontSize, dim);
        DrawText("C: show/hide colliders", hx, hy + lineH * 5, fontSize, dim);
        DrawText("N: show/hide interaction areas", hx, hy + lineH * 6, fontSize, dim);
        DrawText("G: show/hide placement grid", hx, hy + lineH * 7, fontSize, dim);
        DrawText("B: show/hide grid bounds", hx, hy + lineH * 8, fontSize, dim);
        DrawText("tab: show/hide all instructions above", hx, hy + lineH * 9, fontSize, dim);
    }
    EndDrawing();
}
