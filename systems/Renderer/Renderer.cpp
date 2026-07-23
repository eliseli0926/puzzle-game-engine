//
// Created by Elise Li on 2026/5/29.
//

#include "Renderer.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include "Animation/Sprite.h"

void DrawGameObject(Entity& entity, Entity& player, MyCamera& camera, bool showCollider, Game& game)
{
    double windowWidthPx = GetScreenWidth();
    double windowHeightPx = GetScreenHeight();

    double minDim = std::min(windowWidthPx, windowHeightPx);
    double pxPerGameUnit = minDim / 2;

    double originXPx = windowWidthPx / 2;
    double originYPx = windowHeightPx / 2;

    double objXPx, objYPx;

    if (camera.latch)
    {
        objXPx = originXPx + (entity.x - player.x) * pxPerGameUnit;
        objYPx = originYPx - (entity.y - player.y) * pxPerGameUnit;
        camera.x = player.x;
        camera.y = player.y;
    } else
    {
        objXPx = originXPx + (entity.x - camera.x) * pxPerGameUnit;
        objYPx = originYPx - (entity.y - camera.y) * pxPerGameUnit;
    }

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

    if (showCollider)
    {
        double cWidthPx  = entity.cWidth  * pxPerGameUnit;
        double cHeightPx = entity.cHeight * pxPerGameUnit;
        Rectangle rect = {
            static_cast<float>(std::round(objXPx - cWidthPx  / 2)),
            static_cast<float>(std::round(objYPx - cHeightPx / 2)),
            static_cast<float>(std::round(cWidthPx)),
            static_cast<float>(std::round(cHeightPx))
        };
        DrawRectangleLinesEx(rect, 2.0f, RED);
    }
}

void Renderer::DrawFrame(Game& game)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (auto& e : game.entities)
        DrawGameObject(e, game.player, game.camera, game.showCollider, game);
    DrawGameObject(game.player, game.player, game.camera, game.showCollider, game);

    const int hx = 10, hy = 10, lineH = 20, fontSize = 16;
    const Color dim = DARKGRAY;
    DrawText(TextFormat("FPS: %.3f", 1.0f / GetFrameTime()), hx, hy, fontSize, dim);
    DrawText("Arrow keys: move player", hx, hy + lineH, fontSize, dim);
    DrawText("WASD: move camera", hx, hy + lineH * 2, fontSize, dim);
    DrawText("L: latch / unlatch camera", hx, hy + lineH * 3, fontSize, dim);
    DrawText("C: show/hide colliders", hx, hy + lineH * 4, fontSize, dim);

    EndDrawing();
}
