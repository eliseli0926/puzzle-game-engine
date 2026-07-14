//
// Created by Elise Li on 2026/7/13.
//

#include "SpriteManager.h"

SpriteId SpriteManager::createSprite(const std::string& sourceFile, uint16_t colCt, uint16_t rowCt)
{
    sprites.push_back(Sprite{sourceFile, colCt, rowCt});
    return sprites.size();
}

Sprite* SpriteManager::getSprite(SpriteId id)
{
    return &sprites[id-1];
}