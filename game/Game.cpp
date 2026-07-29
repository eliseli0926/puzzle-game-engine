//
// Created by Elise Li on 2026/5/29.
//

#include "Game.h"
#include <cmath>

EntityId Game::createEntity(float x, float y, float vx, float vy,
                             float width, float height, float cWidth,
                             float cHeight, GameColor color, SpriteId spriteId)
{
    Entity e;
    e.x = x; e.y = y;
    e.vx = vx; e.vy = vy;
    e.width = width; e.height = height;
    e.cWidth = cWidth; e.cHeight = cHeight;
    e.color = color;
    e.spriteId = spriteId;
    entities.push_back(e);
    return EntityId{(uint32_t)(entities.size() - 1), 0};
}

Entity* Game::findEntity(EntityId entityId)
{
    return &entities[entityId.EntityIndex];
}

void Game::onStart()
{
    loadAssets();

}

void Game::Update(InputManager& inputManager)
{
    if (inputManager.cameraLatch) camera.latch = !camera.latch;
    if (inputManager.cameraUp)
    {
        camera.y += camera.speed * frameDt;
        camera.latch = false;
    }
    if (inputManager.cameraDown)
    {
        camera.y -= camera.speed * frameDt;
        camera.latch = false;
    }
    if (inputManager.cameraRight)
    {
        camera.x += camera.speed * frameDt;
        camera.latch = false;
    }
    if (inputManager.cameraLeft)
    {
        camera.x -= camera.speed * frameDt;
        camera.latch = false;
    }
    if (inputManager.showCollider) showCollider = !showCollider;
    if (inputManager.showInventory) showInventory = !showInventory;

    player.vx = 0;
    if (inputManager.moveLeft) player.vx = -player.speed;
    else if (inputManager.moveRight) player.vx = player.speed;

    player.vy = 0;
    if (inputManager.moveUp) player.vy =  player.speed;
    else if (inputManager.moveDown) player.vy = -player.speed;

    player.x += player.vx * frameDt;
    player.y += player.vy * frameDt;

    AnimationTypeId desiredAnimId = player.animationData.animationTypeId;
    if (player.vy > 0) desiredAnimId = walkUpAnimId;
    else if (player.vy < 0) desiredAnimId = walkDownAnimId;
    else if (player.vx < 0) desiredAnimId = walkLeftAnimId;
    else if (player.vx > 0) desiredAnimId = walkRightAnimId;
    else desiredAnimId = playerIdleAnimId;

    bool alreadyPlaying = player.animationData.animationTypeId == desiredAnimId
                            && player.animationData.state == AnimationData::PLAYING;
    if (!alreadyPlaying) AnimationSystem::startAnimation(player, desiredAnimId);


    animationSystem.update(*this, frameDt);
}
