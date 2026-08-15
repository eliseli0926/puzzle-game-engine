//
// Created by Elise Li on 2026/8/14.
//

#include "CharMapping.h"
#include "raylib.h"

int CharMapping::CharToFrameIndex(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'Z') return 10 + (c - 'A');
    if (c >= 'a' && c <= 'z') return 36 + (c - 'a');
    if (c == ' ') return 62;
    if (c == ',') return 63;
    if (c == '.') return 64;
    if (c == '!') return 65;
    if (c == '"') return 66;
    if (c == '-') return 67;
    if (c == '(') return 68;
    if (c == ')') return 69;
    if (c == '~') return 70;
    if (c == ':') return 71;
    if (c == '*') return 72;
    if (c == '?') return 73;
    return -1;
}

void CharMapping::DrawText(Sprite& charsSpriteSheet, const std::string& text, float xPx, float yPx, float frameSizePx,  float frameGapPx)
{
    float cursorXPx = xPx;
    for (char c : text)
    {
        int frameIndex = CharToFrameIndex(c);
        if (frameIndex != -1)
        {
            Rectangle srcRect = charsSpriteSheet.GetSourceRect(static_cast<uint16_t>(frameIndex));
            DrawTexturePro(charsSpriteSheet.texture2D, srcRect,
                            Rectangle{ cursorXPx, yPx, frameSizePx, frameSizePx },
                            {}, 0, WHITE);
        }
        cursorXPx += frameGapPx;
    }
}
