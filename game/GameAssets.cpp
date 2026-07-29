//
// Created by Elise Li on 2026/7/23.
//
#include "Game.h"

void Game::loadAssets()
{
    SpriteId playerSpriteId = spriteManager.createSprite("assets/sprites/player.png", 6, 5);
    playerIdleAnimId = animationSystem.createAnimation(LOOP, 1.0f, 0, 6);
    walkDownAnimId = animationSystem.createAnimation(LOOP, 0.8f, 12, 6);
    walkUpAnimId = animationSystem.createAnimation(LOOP, 0.8f, 6, 6);
    walkLeftAnimId = animationSystem.createAnimation(LOOP, 0.8f, 18, 6);
    walkRightAnimId = animationSystem.createAnimation(LOOP, 0.8f, 24, 6);
    player = Entity { .width = 0.3f,  .height = 0.3f, .cWidth = 0.1f, .cHeight = 0.08f, .speed = 0.3f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };
    houseAnimId = animationSystem.createAnimation(LOOP, 2.0f, 0, 4);
    SpriteId house19SpriteId = spriteManager.createSprite("assets/sprites/house19.png", 4, 1);
    Entity house19 { .x = 0.0f,  .y = 1.0f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house19SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house19);
    SpriteId house18SpriteId = spriteManager.createSprite("assets/sprites/house18.png", 4, 1);
    Entity house18 { .x = -0.58f, .y = 1.0f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house18SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house18);
}
