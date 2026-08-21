//
// Created by Elise Li on 2026/8/16.
//

#include "DialogueSystem.h"
#include "game/Game.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Renderer/Renderer.h"

void DialogueSystem::update(Game& game, InputManager& inputManager)
{
    if (active)
    {
        if (inputManager.enterPressed) active = false;
        return;
    }

    Entity* nearbyEntity = game.interactionSystem.nearbyEntity;
    if (nearbyEntity && inputManager.mouseLeftClicked)
    {
        Vector2 mouseScreenPos{ static_cast<float>(inputManager.mouseScreenX), static_cast<float>(inputManager.mouseScreenY) };
        bool hit = Renderer::IsMouseOverWorldRect(mouseScreenPos,
            nearbyEntity->x + nearbyEntity->iX, nearbyEntity->y + nearbyEntity->iY,
            nearbyEntity->iWidth / 2, nearbyEntity->iHeight / 2,
            game.player, game.camera);
        if (hit)
        {
            if (nearbyEntity->type >= ENTITY_TYPE_HOUSE_1 && nearbyEntity->type <= ENTITY_TYPE_HOUSE_18)
            {
                active = true;
                text = "No one answers.";
            }
        }
    }
}