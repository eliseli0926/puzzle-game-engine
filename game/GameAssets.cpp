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
    constexpr float kHouseCollisionWidth = 0.44f;
    constexpr float kHouseCollisionHeight = 0.58f;
    constexpr float kHouseInteractionOffsetX = 0.0f;
    constexpr float kHouseInteractionOffsetY = -0.28f;
    constexpr float kHouseInteractionWidth = 0.17f;
    constexpr float kHouseInteractionHeight = 0.4f;
    constexpr float kHouseSpacingX = 0.42f;

    Entity makeHouse(float x, float y, EntityType type, SpriteId spriteId)
    {
        return Entity {
            .x = x, .y = y,
            .width = kHouseWidth, .height = kHouseHeight,
            .cX = kHouseCollisionOffsetX, .cY = kHouseCollisionOffsetY,
            .cWidth = kHouseCollisionWidth, .cHeight = kHouseCollisionHeight,
            .iX = kHouseInteractionOffsetX, .iY = kHouseInteractionOffsetY,
            .iWidth = kHouseInteractionWidth, .iHeight = kHouseInteractionHeight,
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
    player = Entity { .x = 0.2f,  .y = 0.3f,  .width = 0.3f,  .height = 0.3f,  .cY = -0.08f,  .cWidth = 0.11f, .cHeight = 0.06f, .speed = 0.3f, .color = blue, .type = ENTITY_TYPE_PLAYER, .spriteId = playerSpriteId, .animationData = { .animationTypeId = walkDownAnimId } };

    SpriteId houseSpriteId = spriteManager.createSprite("assets/sprites/house.png", 1, 1);
    addHouseRow(entities, 0.0f, 0.8f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_18, ENTITY_TYPE_HOUSE_17 });
    addHouseRow(entities, -1.1f, 0.3f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_16, ENTITY_TYPE_HOUSE_15, ENTITY_TYPE_HOUSE_14, ENTITY_TYPE_HOUSE_13, ENTITY_TYPE_HOUSE_12 });

    SpriteId churchSpriteId = spriteManager.createSprite("assets/sprites/church.png", 1, 1);
    Entity church { .x = 2.0f,  .y = -1.0f,  .width =  1.2f,  .height = 1.2f,  .cX = -0.008f,  .cY = -0.12f,  .cWidth = 0.87f,  .cHeight = 0.9f,  .type = ENTITY_TYPE_CHURCH,  .spriteId = churchSpriteId };
    entities.push_back(church);

    addHouseRow(entities, -1.1f, -0.8f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_11, ENTITY_TYPE_HOUSE_10 });

    inventorySpriteId = spriteManager.createSprite("assets/sprites/slots.png", 1, 1);
    brickRoadCompleteSpriteId = spriteManager.createSprite("assets/sprites/brick_road_complete.png", 1, 1);
    brickRoadRight1SpriteId = spriteManager.createSprite("assets/sprites/brick_road_right1.png", 1, 1);
    brickRoadRight2SpriteId = spriteManager.createSprite("assets/sprites/brick_road_right2.png", 1, 1);
    brickRoadRight3SpriteId = spriteManager.createSprite("assets/sprites/brick_road_right3.png", 1, 1);
    brickRoadLeft1SpriteId = spriteManager.createSprite("assets/sprites/brick_road_left1.png", 1, 1);
    brickRoadLeft2SpriteId = spriteManager.createSprite("assets/sprites/brick_road_left2.png", 1, 1);
    brickRoadLeft3SpriteId = spriteManager.createSprite("assets/sprites/brick_road_left3.png", 1, 1);
    brickRoadTop1SpriteId = spriteManager.createSprite("assets/sprites/brick_road_top1.png", 1, 1);
    brickRoadTop2SpriteId = spriteManager.createSprite("assets/sprites/brick_road_top2.png", 1, 1);
    brickRoadTop3SpriteId = spriteManager.createSprite("assets/sprites/brick_road_top3.png", 1, 1);
    brickRoadBottom1SpriteId = spriteManager.createSprite("assets/sprites/brick_road_bottom1.png", 1, 1);
    brickRoadBottom2SpriteId = spriteManager.createSprite("assets/sprites/brick_road_bottom2.png", 1, 1);
    brickRoadBottom3SpriteId = spriteManager.createSprite("assets/sprites/brick_road_bottom3.png", 1, 1);
    brickRoadTopLeftSpriteId = spriteManager.createSprite("assets/sprites/brick_road_top_left.png", 1, 1);
    brickRoadTopRightSpriteId = spriteManager.createSprite("assets/sprites/brick_road_top_right.png", 1, 1);
    brickRoadBottomLeftSpriteId = spriteManager.createSprite("assets/sprites/brick_road_bottom_left.png", 1, 1);
    brickRoadBottomRightSpriteId = spriteManager.createSprite("assets/sprites/brick_road_bottom_right.png", 1, 1);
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

    addHouseRow(entities, -2.525f, -1.38f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_9, ENTITY_TYPE_HOUSE_8, ENTITY_TYPE_HOUSE_7, ENTITY_TYPE_HOUSE_6, ENTITY_TYPE_HOUSE_5 });
    addHouseRow(entities, -2.525f, -2.48f, kHouseSpacingX, houseSpriteId,{ ENTITY_TYPE_HOUSE_4, ENTITY_TYPE_HOUSE_3, ENTITY_TYPE_HOUSE_2, ENTITY_TYPE_HOUSE_1 });

    SpriteId schoolSpriteId = spriteManager.createSprite("assets/sprites/school.png", 1, 1);
    Entity school { .x = 0.4f,  .y = -3.25f,  .width =  1.8f,  .height = 1.7f,  .cX = 0.0f,  .cY = -0.2f,  .cWidth = 1.58f,  .cHeight = 0.75f,  .type = ENTITY_TYPE_SCHOOL,  .spriteId = schoolSpriteId };
    entities.push_back(school);

    charsSpriteSheetId = spriteManager.createSprite("assets/sprites/chars.png", 10, 8);

    SpriteId streetlampSpriteId = spriteManager.createSprite("assets/sprites/street_lamp.png", 1, 1);
    Entity streetlamp_19 { .x = 0.19f, .y = 0.35f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_19);
    Entity streetlamp_17 { .x = -0.87f, .y = -0.15f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_17);
    Entity streetlamp_14 { .x = -2.13f, .y = -0.15f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_14);
    Entity streetlamp_12 { .x = -0.87f, .y = -1.25f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_12);
    Entity streetlamp_10 { .x = -2.29f, .y = -1.83f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_10);
    Entity streetlamp_7 { .x = -3.55f, .y = -1.83f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_7);
    Entity streetlamp_5 { .x = -2.29f, .y = -2.93f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_5);
    Entity streetlamp_2 { .x = -3.55f, .y = -2.93f,  .width = 0.7f,  .height = 0.9f,  .cX = 0.02f,  .cY = -0.08f,  .cWidth = 0.06f,  .cHeight = 0.02f,  .spriteId = streetlampSpriteId };
    entities.push_back(streetlamp_2);

    SpriteId manholeCoverSpriteId = spriteManager.createSprite("assets/sprites/manhole_cover_min.png", 1, 1);
    Entity manholeCover_1 { .x = -0.58f, .y = 0.49f,  .width = 0.45f,  .height = 0.45f,  .type = ENTITY_TYPE_MANHOLE_COVER_1,  .spriteId = manholeCoverSpriteId,  .iWidth = 0.08f, .iHeight = 0.08f,  .iY = -0.17f };
    entities.push_back(manholeCover_1);
    manholeCoverMaxSpriteId = spriteManager.createSprite("assets/sprites/manhole_cover_max.png", 3, 3);

    SpriteId postBoxSpriteId = spriteManager.createSprite("assets/sprites/post_box.png", 1, 1);
    Entity postBox { .x = -0.6f, .y = -0.15f,  .width = 0.35f,  .height = 0.3f,  .cX = 0.0f,  .cY = -0.2f,  .cWidth = 0.05f,  .cHeight = 0.04f,  .type = ENTITY_TYPE_POST_BOX,  .spriteId = postBoxSpriteId };
    entities.push_back(postBox);

    frameSpriteId = spriteManager.createSprite("assets/sprites/frame.png", 1, 1);

}
