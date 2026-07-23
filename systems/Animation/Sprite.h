//
// Created by Elise Li on 2026/7/13.
//

#ifndef PUZZLE_GAME_ENGINE_SPRITE_H
#define PUZZLE_GAME_ENGINE_SPRITE_H
#include <cstdint>
#include <string>
#include "raylib.h"

struct Sprite
{
    Texture2D texture2D;
    Sprite(const std::string& sourceFile, uint16_t colCt, uint16_t rowCt);
    Sprite(Sprite&& other) noexcept;
    Sprite& operator=(Sprite&& other) noexcept;
    ~Sprite() { UnloadTexture(texture2D); }

    Rectangle GetSourceRect(uint16_t frameIndex);

    private:
        uint16_t colCt;
        uint16_t rowCt;
        uint32_t colWidth;
        uint32_t rowHeight;
};


#endif //PUZZLE_GAME_ENGINE_SPRITE_H