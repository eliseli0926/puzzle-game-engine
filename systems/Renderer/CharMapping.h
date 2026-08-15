//
// Created by Elise Li on 2026/8/14.
//

#ifndef PUZZLE_GAME_ENGINE_CHARMAPPING_H
#define PUZZLE_GAME_ENGINE_CHARMAPPING_H
#include <string>
#include "Animation/Sprite.h"

struct CharMapping
{
    static int CharToFrameIndex(char c);
    static void DrawText(Sprite& charsSpriteSheet, const std::string& text, float xPx, float yPx, float frameSizePx, float frameGap);
};


#endif //PUZZLE_GAME_ENGINE_CHARMAPPING_H