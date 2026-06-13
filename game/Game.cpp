//
// Created by Elise Li on 2026/5/29.
//

#include "Game.h"
#include "world/World.h"

void Game::onStart()
{
    entities.push_back(outerBorder);
    entities.push_back(innerBorder);
}

void Game::Update(InputManager& inputManager)
{
    if (inputManager.moveLeft)
    {
        player.vx = -player.speed;
    }
    else if (inputManager.moveRight)
    {
        player.vx =  player.speed;
    }
    else
    {
        player.vx = 0;
    }
    player.x += player.vx * World::frameDt;
    // player.y += player.vy * World::frameDt;
}

void Game::Update()
{
    player.x += player.vx * World::frameDt;
    // player.y += player.vy * World::frameDt;
}
