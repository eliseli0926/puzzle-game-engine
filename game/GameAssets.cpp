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
    player = Entity { .width = 0.3f,  .height = 0.3f, .cWidth = 0.13f, .cHeight = 0.08f, .speed = 0.3f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };
    houseAnimId = animationSystem.createAnimation(LOOP, 2.0f, 0, 4);
    SpriteId house19SpriteId = spriteManager.createSprite("assets/sprites/house19.png", 4, 1);
    Entity house19 { .x = 0.0f,  .y = 1.0f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house19SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house19);
    SpriteId house18SpriteId = spriteManager.createSprite("assets/sprites/house18.png", 4, 1);
    Entity house18 { .x = -0.58f, .y = 1.0f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house18SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house18);
    SpriteId house17SpriteId = spriteManager.createSprite("assets/sprites/house17.png", 4, 1);
    Entity house17 { .x = -1.2f, .y = 0.5f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house17SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house17);
    SpriteId house16SpriteId = spriteManager.createSprite("assets/sprites/house16.png", 4, 1);
    Entity house16 { .x = -1.78f, .y = 0.5f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house16SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house16);
    SpriteId house15SpriteId = spriteManager.createSprite("assets/sprites/house15.png", 4, 1);
    Entity house15 { .x = -2.36f, .y = 0.5f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house15SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house15);
    SpriteId house14SpriteId = spriteManager.createSprite("assets/sprites/house14.png", 4, 1);
    Entity house14 { .x = -2.94f, .y = 0.5f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house14SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house14);
    SpriteId house13SpriteId = spriteManager.createSprite("assets/sprites/house13.png", 4, 1);
    Entity house13 { .x = -3.52f, .y = 0.5f,  .width =  0.8f,  .height = 1.0f,  .cWidth = 0.5f,  .cHeight = 0.7f,  .spriteId = house13SpriteId,  .animationData = { .animationTypeId = houseAnimId,  .state = AnimationData::PLAYING} };
    entities.push_back(house13);
}
