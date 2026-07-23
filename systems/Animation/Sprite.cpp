//
// Created by Elise Li on 2026/7/13.
//

#include "Sprite.h"

Sprite::Sprite(const std::string& sourceFile, uint16_t colCt, uint16_t rowCt) :
    colCt(colCt), rowCt(rowCt), colWidth(0), rowHeight(0)
{
    texture2D = LoadTexture(sourceFile.c_str());
    colWidth = static_cast<uint32_t>(texture2D.width) / colCt;
    rowHeight = static_cast<uint32_t>(texture2D.height) / rowCt;
}

Sprite::Sprite(Sprite&& other) noexcept :
    texture2D(other.texture2D), colCt(other.colCt), rowCt(other.rowCt),
    colWidth(other.colWidth), rowHeight(other.rowHeight)
{
    other.texture2D = Texture2D{};
}

Sprite& Sprite::operator=(Sprite&& other) noexcept
{
    if (this != &other)
    {
        UnloadTexture(texture2D);
        texture2D = other.texture2D;
        colCt = other.colCt;
        rowCt = other.rowCt;
        colWidth = other.colWidth;
        rowHeight = other.rowHeight;
        other.texture2D = Texture2D{};
    }
    return *this;
}

Rectangle Sprite::GetSourceRect(uint16_t frameIndex)
{
    const uint16_t col = static_cast<uint16_t>(frameIndex % colCt);
    const uint16_t row = static_cast<uint16_t>(frameIndex / colCt);

    return Rectangle{
        static_cast<float>(col * colWidth),
        static_cast<float>(row * rowHeight),
        static_cast<float>(colWidth),
        static_cast<float>(rowHeight)
    };
}
