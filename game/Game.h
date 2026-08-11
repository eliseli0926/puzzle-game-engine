//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_GAME_H
#define PUZZLE_GAME_ENGINE_GAME_H
#include <vector>

#include "world/Entity.h"
#include "world/MyCamera.h"
#include "world/EngineTypes.h"
#include "systems/InputManager/InputManager.h"
#include "systems/Animation/SpriteManager.h"
#include "systems/Animation/AnimationSystem.h"
#include "InventorySystem/Inventory.h"

struct Game
{
    std::vector<Entity> entities;
    MyCamera camera;
    bool showCollider = false;
    bool showInventory = false;
    SpriteManager spriteManager;
    AnimationSystem animationSystem;
    Inventory inventory;
    AnimationTypeId playerIdleAnimId;
    AnimationTypeId walkDownAnimId;
    AnimationTypeId runDownAnimId;
    AnimationTypeId walkUpAnimId;
    AnimationTypeId runUpAnimId;
    AnimationTypeId walkLeftAnimId;
    AnimationTypeId runLeftAnimId;
    AnimationTypeId walkRightAnimId;
    AnimationTypeId runRightAnimId;
    Entity player;
    float playerEnergy = 80.0f;
    SpriteId inventorySpriteId = spriteManager.createSprite("assets/sprites/slots.png", 1, 1);

    EntityId createEntity(float x, float y, float vx, float vy,
                          float width, float height,
                          float cWidth, float cHeight,
                          GameColor color, SpriteId spriteId);
    Entity* findEntity(EntityId entityId);
    void loadAssets();

    void onStart();
    void Update(InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_GAME_H