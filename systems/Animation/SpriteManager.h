//
// Created by Elise Li on 2026/7/13.
//

#ifndef PUZZLE_GAME_ENGINE_SPRITEMANAGER_H
#define PUZZLE_GAME_ENGINE_SPRITEMANAGER_H
#include "Sprite.h"
#include "world/EngineTypes.h"
#include <vector>

struct SpriteManager
{
    SpriteId createSprite(const std::string& sourceFile, uint16_t colCt, uint16_t rowCt);
    Sprite* getSprite(SpriteId id);

    private:
        std::vector<Sprite> sprites;
};


#endif //PUZZLE_GAME_ENGINE_SPRITEMANAGER_H