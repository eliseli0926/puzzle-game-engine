//
// Created by Elise Li on 2026/5/29.
//

#include "Renderer.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

void DrawGameObject(Entity& entity, Entity player, MyCamera& camera)
{
    double windowWidthPx = GetScreenWidth();
    double windowHeightPx = GetScreenHeight();

    double minDim = std::min(windowWidthPx, windowHeightPx);
    double pxPerGameUnit = minDim / 2;

    double originXPx = windowWidthPx / 2;
    double originYPx = windowHeightPx / 2;

    double objXPx;
    double objYPx;

    objXPx = originXPx + (entity.x - player.x) * pxPerGameUnit;
    objYPx = originYPx - (entity.y - player.y) * pxPerGameUnit;
    camera.x = player.x;
    camera.y = player.y;

    double objWidthPx = entity.width * pxPerGameUnit;
    double objHeightPx = entity.height * pxPerGameUnit;
    Color c = {entity.color.r, entity.color.g, entity.color.b, entity.color.a};
    DrawRectangle(static_cast<int>(std::round(objXPx - objWidthPx / 2)),
                  static_cast<int>(std::round(objYPx - objHeightPx / 2)),
                  static_cast<int>(std::round(objWidthPx)),
                  static_cast<int>(std::round(objHeightPx)),
                  c);

};

void Renderer::DrawFrame(Game& game)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    for (auto& e : game.entities)
        DrawGameObject(e, game.player, game.camera);
    DrawGameObject(game.player, game.player, game.camera);
    EndDrawing();
}