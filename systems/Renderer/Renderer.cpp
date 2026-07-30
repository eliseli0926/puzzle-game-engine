//
// Created by Elise Li on 2026/5/29.
//

#include "Renderer.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include "Animation/Sprite.h"

static float windowWidthPx;
static float windowHeightPx;
static float pxPerGameUnit;

void Renderer::DrawGameObject(Entity& entity, Entity& player, MyCamera& camera, bool showCollider, Game& game)
{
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
    windowWidthPx = static_cast<float>(GetScreenWidth());
    windowHeightPx = static_cast<float>(GetScreenHeight());
    pxPerGameUnit = std::min(windowWidthPx, windowHeightPx) / 2;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    std::vector<Entity*> drawOrder;
    drawOrder.reserve(game.entities.size() + 1);
    for (auto& e : game.entities) drawOrder.push_back(&e);
    drawOrder.push_back(&game.player);
    std::sort(drawOrder.begin(), drawOrder.end(), [](Entity* a, Entity* b) { return a->y > b->y; });

    for (auto* e : drawOrder) DrawGameObject(*e, game.player, game.camera, game.showCollider, game);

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

    const int hx = 10, hy = 10, lineH = 20, fontSize = 16;
    const Color dim = DARKGRAY;
    DrawText(TextFormat("FPS: %.3f", 1.0f / GetFrameTime()), hx, hy, fontSize, dim);
    DrawText("Arrow keys: move player", hx, hy + lineH, fontSize, dim);
    DrawText("WASD: move camera", hx, hy + lineH * 2, fontSize, dim);
    DrawText("L: latch / unlatch camera", hx, hy + lineH * 3, fontSize, dim);
    DrawText("C: show/hide colliders", hx, hy + lineH * 4, fontSize, dim);

    EndDrawing();
}
