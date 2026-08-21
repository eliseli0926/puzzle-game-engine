//
// Created by Elise Li on 2026/5/29.
//

#include "Game.h"

Entity* Game::findEntityByType(EntityType type)
{
    for (auto& e : entities)
        if (e.type == type)
            return &e;
    return nullptr;
}

void Game::onStart()
{
    loadAssets();

}

void Game::Update(InputManager& inputManager)
{
    interactionSystem.update(*this);
    dialogueSystem.update(*this, inputManager);
    slidingPuzzleSystem.update(*this, inputManager);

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
    if (inputManager.showInteraction) showInteraction = !showInteraction;
    if (inputManager.showInventory) showInventory = !showInventory;
    if (inputManager.showGrid) showGrid = !showGrid;
    if (inputManager.showGridBounds) showGridBounds = !showGridBounds;
    if (inputManager.showInstructions) showInstructions = !showInstructions;

    bool isMoving = !dialogueSystem.active && (inputManager.moveLeft || inputManager.moveRight || inputManager.moveUp || inputManager.moveDown);
    bool isRunning = inputManager.speedup && isMoving;

    player.vx = 0;
    if (!dialogueSystem.active)
    {
        if (inputManager.moveLeft)
        {
            player.vx = isRunning ? -player.speed*2.5 : -player.speed;
        }
        else if (inputManager.moveRight)
        {
            player.vx = isRunning ? player.speed*2.5 : player.speed;
        }
    }

    player.vy = 0;
    if (!dialogueSystem.active)
    {
        if (inputManager.moveUp) player.vy = isRunning ? player.speed*2 : player.speed;
        else if (inputManager.moveDown) player.vy = isRunning ? -player.speed*2 : -player.speed;
    }

    player.x += player.vx * frameDt;
    player.y += player.vy * frameDt;

    AnimationTypeId desiredAnimId;
    if (player.vy > 0) desiredAnimId = isRunning ? runUpAnimId : walkUpAnimId;
    else if (player.vy < 0) desiredAnimId = isRunning ? runDownAnimId : walkDownAnimId;
    else if (player.vx < 0) desiredAnimId = isRunning ? runLeftAnimId : walkLeftAnimId;
    else if (player.vx > 0) desiredAnimId = isRunning ? runRightAnimId : walkRightAnimId;
    else desiredAnimId = playerIdleAnimId;

    bool alreadyPlaying = player.animationData.animationTypeId == desiredAnimId && player.animationData.state == AnimationData::PLAYING;
    if (!alreadyPlaying) AnimationSystem::startAnimation(player, desiredAnimId);
    animationSystem.update(*this, frameDt);
}