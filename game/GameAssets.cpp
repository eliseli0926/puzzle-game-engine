//
// Created by Elise Li on 2026/7/23.
//
#include "Game.h"
#include <initializer_list>

namespace
{
    constexpr float kHouseWidth = 0.8f;
    constexpr float kHouseHeight = 0.9f;
    constexpr float kHouseCollisionOffsetX = -0.02f;
    constexpr float kHouseCollisionOffsetY = -0.08f;
    constexpr float kHouseCollisionWidth = 0.46f;
    constexpr float kHouseCollisionHeight = 0.52f;
    constexpr float kHouseSpacingX = 0.42f;

    Entity makeHouse(float x, float y, EntityType type, SpriteId spriteId)
    {
        return Entity {
            .x = x, .y = y,
            .width = kHouseWidth, .height = kHouseHeight,
            .cX = kHouseCollisionOffsetX, .cY = kHouseCollisionOffsetY,
            .cWidth = kHouseCollisionWidth, .cHeight = kHouseCollisionHeight,
            .type = type, .spriteId = spriteId
        };
    }

    void addHouseRow(std::vector<Entity>& entities, float startX, float y, float spacing, SpriteId spriteId, std::initializer_list<EntityType> types)
    {
        float x = startX;
        for (EntityType type : types)
        {
            entities.push_back(makeHouse(x, y, type, spriteId));
            x -= spacing;
        }
    }
}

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
    player = Entity { .x = -2.03f,  .y = -1.25f,  .width = 0.3f,  .height = 0.3f,  .cY = -0.08f,  .cWidth = 0.11f, .cHeight = 0.06f, .speed = 0.3f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };

    SpriteId houseSpriteId = spriteManager.createSprite("assets/sprites/house.png", 1, 1);
    addHouseRow(entities, 0.0f, 0.8f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_19, ENTITY_TYPE_HOUSE_18 });
    addHouseRow(entities, -1.1f, 0.3f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_17, ENTITY_TYPE_HOUSE_16, ENTITY_TYPE_HOUSE_15, ENTITY_TYPE_HOUSE_14, ENTITY_TYPE_HOUSE_13 });

    SpriteId churchSpriteId = spriteManager.createSprite("assets/sprites/church.png", 1, 1);
    Entity church { .x = 0.9f,  .y = -1.0f,  .width =  1.2f,  .height = 1.2f,  .cX = -0.008f,  .cY = -0.12f,  .cWidth = 0.87f,  .cHeight = 0.9f,  .type = ENTITY_TYPE_CHURCH,  .spriteId = churchSpriteId };
    entities.push_back(church);

    addHouseRow(entities, -1.1f, -0.8f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_12, ENTITY_TYPE_HOUSE_11 });

    inventorySpriteId = spriteManager.createSprite("assets/sprites/slots.png", 1, 1);
    brickRoadSpriteId = spriteManager.createSprite("assets/sprites/brick_road.png", 1, 1);
    asphaltRoadSpriteId = spriteManager.createSprite("assets/sprites/asphalt_road.png", 1, 1);
    sidewalkMiddleSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_middle.png", 1, 1);
    sidewalkLeftCornerSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_left_corner.png", 1, 1);
    sidewalkRightCornerSpriteId = spriteManager.createSprite("assets/sprites/sidewalk_right_corner.png", 1, 1);
    SpriteId archwayLeftSpriteId = spriteManager.createSprite("assets/sprites/archway_left.png", 1, 1);
    SpriteId archwayRightSpriteId = spriteManager.createSprite("assets/sprites/archway_right.png", 1, 1);
    Entity archwayRight { .x = -2.028f, .y = -1.22f,  .width =  0.82f,  .height = 1.33f,  .cX = 0.2f,  .cY = 0.08f,  .cWidth = 0.17f,  .cHeight = 0.35f,  .spriteId = archwayRightSpriteId };
    entities.push_back(archwayRight);
    Entity archwayLeft { .x = -2.031f, .y = -1.34f,  .width =  0.82f,  .height = 1.045f,  .cX = -0.21f,  .cY = -0.2f,  .cWidth = 0.18f,  .cHeight = 0.42f,  .spriteId = archwayLeftSpriteId };
    entities.push_back(archwayLeft);

    addHouseRow(entities, -2.525f, -1.41f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_10, ENTITY_TYPE_HOUSE_9, ENTITY_TYPE_HOUSE_8, ENTITY_TYPE_HOUSE_7, ENTITY_TYPE_HOUSE_6 });

    SpriteId schoolSpriteId = spriteManager.createSprite("assets/sprites/school.png", 1, 1);
    Entity school { .x = -3.0f,  .y = -3.5f,  .width =  1.8f,  .height = 1.6f,  .cX = 0.0f,  .cY = -0.2f,  .cWidth = 1.58f,  .cHeight = 0.75f,  .type = ENTITY_TYPE_SCHOOL,  .spriteId = schoolSpriteId };
    entities.push_back(school);

    charsSpriteSheetId = spriteManager.createSprite("assets/sprites/chars.png", 10, 8);

    SpriteId streetlampSpriteId = spriteManager.createSprite("assets/sprites/street_lamp.png", 1, 1);
    Entity streetlamp_1 { .x = 0.0f, .y = 0.4f,  .width = 0.6f,  .height = 0.6f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_1);
}
