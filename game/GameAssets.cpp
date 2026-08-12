//
// Created by Elise Li on 2026/7/23.
//
#include "Game.h"

void Game::loadAssets()
{
    SpriteId playerSpriteId = spriteManager.createSprite("assets/sprites/player.png", 6, 5);
    playerIdleAnimId = animationSystem.createAnimation(LOOP, 1.0f, 0, 6);
    walkDownAnimId = animationSystem.createAnimation(LOOP, 0.8f, 12, 6);
    runDownAnimId = animationSystem.createAnimation(LOOP, 0.6f, 12, 6);
    walkUpAnimId = animationSystem.createAnimation(LOOP, 0.8f, 6, 6);
    runUpAnimId = animationSystem.createAnimation(LOOP, 0.6f, 6, 6);
    walkLeftAnimId = animationSystem.createAnimation(LOOP, 0.8f, 18, 6);
    runLeftAnimId = animationSystem.createAnimation(LOOP, 0.6f, 18, 6);
    walkRightAnimId = animationSystem.createAnimation(LOOP, 0.8f, 24, 6);
    runRightAnimId = animationSystem.createAnimation(LOOP, 0.6f, 24, 6);
    player = Entity { .x = -1.0f,  .y = 0.0f,  .width = 0.3f,  .height = 0.3f,  .cY = -0.08f,  .cWidth = 0.11f, .cHeight = 0.06f, .speed = 0.3f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };
    SpriteId houseSpriteId = spriteManager.createSprite("assets/sprites/house.png", 1, 1);
    Entity house19 { .x = 0.0f,  .y = 1.1f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_19,  .spriteId = houseSpriteId };
    entities.push_back(house19);
    Entity house18 { .x = -0.42f, .y = 1.1f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_18,  .spriteId = houseSpriteId };
    entities.push_back(house18);
    Entity house17 { .x = -1.1f, .y = 0.5f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_17,  .spriteId = houseSpriteId };
    entities.push_back(house17);
    Entity house16 { .x = -1.52f, .y = 0.5f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_16,  .spriteId = houseSpriteId };
    entities.push_back(house16);
    Entity house15 { .x = -1.94f, .y = 0.5f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_15,  .spriteId = houseSpriteId };
    entities.push_back(house15);
    Entity house14 { .x = -2.36f, .y = 0.5f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_14,  .spriteId = houseSpriteId };
    entities.push_back(house14);
    Entity house13 { .x = -2.78f, .y = 0.5f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_13,  .spriteId = houseSpriteId };
    entities.push_back(house13);

    SpriteId churchSpriteId = spriteManager.createSprite("assets/sprites/church.png", 1, 1);
    Entity church { .x = 0.3f,  .y = -0.6f,  .width =  1.2f,  .height = 1.2f,  .cX = -0.008f,  .cY = -0.1f,  .cWidth = 0.87f,  .cHeight = 0.91f,  .type = ENTITY_TYPE_CHURCH,  .spriteId = churchSpriteId };
    entities.push_back(church);

    Entity house12 { .x = -1.1f, .y = -0.8f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .type = ENTITY_TYPE_HOUSE_12,  .spriteId = houseSpriteId };
    entities.push_back(house12);
    Entity house11 { .x = -1.1f, .y = -0.8f,  .width =  0.8f,  .height = 0.9f,  .cX = -0.02f,  .cY = -0.08f,  .cWidth = 0.46f,  .cHeight = 0.52f,  .spriteId = houseSpriteId };
    entities.push_back(house12);

    inventorySpriteId = spriteManager.createSprite("assets/sprites/slots.png", 1, 1);
    roadBlockSpriteId = spriteManager.createSprite("assets/sprites/road_block.png", 1, 1);
    sidewalkMiddleSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_middle.png", 1, 1);
    sidewalkLeftCornerSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_left_corner.png", 1, 1);
    sidewalkRightCornerSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_right_corner.png", 1, 1);
}
