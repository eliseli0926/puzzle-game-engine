//
// Created by Elise Li on 2026/5/29.
//

#include "Game.h"
#include "world/World.h"

void Game::onStart()
{
    entities.push_back(leftBorder);
    entities.push_back(rightBorder);
    entities.push_back(topBorder);
    entities.push_back(bottomBorder);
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
    if (inputManager.showCollider)
    {
        showCollider = !showCollider;
    }

    player.vx = 0;
    if (inputManager.moveLeft) player.vx = -player.speed;
    else if (inputManager.moveRight) player.vx = player.speed;

    player.vy = 0;
    if (inputManager.moveUp) player.vy =  player.speed;
    else if (inputManager.moveDown) player.vy = -player.speed;

    player.x += player.vx * frameDt;
    player.y += player.vy * frameDt;
}
