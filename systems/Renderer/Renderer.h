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
    static void DrawGameObject(Entity& entity, Entity& player, MyCamera& camera, bool showCollider, Game& game);
};


#endif //PUZZLE_GAME_ENGINE_RENDERER_H