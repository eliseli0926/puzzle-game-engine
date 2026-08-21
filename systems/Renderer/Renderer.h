//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_RENDERER_H
#define PUZZLE_GAME_ENGINE_RENDERER_H
#include "game/Game.h"
#include "raylib.h"

struct Renderer
{
    static void DrawFrame(Game& game);
    static void DrawGameObject(Entity& entity, Entity& player, MyCamera& camera, bool showCollider, bool showInteraction, Game& game);
    static Vector2 WorldToScreen(float worldX, float worldY, Entity& player, MyCamera& camera);
    static Vector2 ScreenToWorld(Vector2 screenPos, Entity& player, MyCamera& camera);
    static bool IsMouseOverWorldRect(Vector2 mouseScreenPos, float worldX, float worldY, float halfWidth, float halfHeight, Entity& player, MyCamera& camera);
    static float PxPerGameUnit();
};


#endif //PUZZLE_GAME_ENGINE_RENDERER_H