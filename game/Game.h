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
#include "systems/Dialogue/DialogueSystem.h"
#include "systems/Interaction/InteractionSystem.h"
#include "systems/Puzzle/SlidingPuzzle/SlidingPuzzleSystem.h"
#include "InventorySystem/Inventory.h"

struct Game
{
    float kZoom = 1.5f;
    std::vector<Entity> entities;
    MyCamera camera;
    bool showCollider = false;
    bool showInteraction = false;
    bool showInventory = false;
    bool showGrid = false;
    bool showGridBounds = false;
    bool showInstructions = false;
    SpriteManager spriteManager;
    AnimationSystem animationSystem;
    DialogueSystem dialogueSystem;
    InteractionSystem interactionSystem;
    SlidingPuzzleSystem slidingPuzzleSystem;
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
    SpriteId inventorySpriteId;
    SpriteId brickRoadCompleteSpriteId;
    SpriteId brickRoadLeft1SpriteId;
    SpriteId brickRoadLeft2SpriteId;
    SpriteId brickRoadLeft3SpriteId;
    SpriteId brickRoadRight1SpriteId;
    SpriteId brickRoadRight2SpriteId;
    SpriteId brickRoadRight3SpriteId;
    SpriteId brickRoadTop1SpriteId;
    SpriteId brickRoadTop2SpriteId;
    SpriteId brickRoadTop3SpriteId;
    SpriteId brickRoadBottom1SpriteId;
    SpriteId brickRoadBottom2SpriteId;
    SpriteId brickRoadBottom3SpriteId;
    SpriteId brickRoadTopLeftSpriteId;
    SpriteId brickRoadTopRightSpriteId;
    SpriteId brickRoadBottomLeftSpriteId;
    SpriteId brickRoadBottomRightSpriteId;
    SpriteId asphaltRoadSpriteId;
    SpriteId sidewalkMiddleSpriteId;
    SpriteId sidewalkLeftCornerSpriteId;
    SpriteId sidewalkRightCornerSpriteId;
    SpriteId charsSpriteSheetId;
    SpriteId frameSpriteId;
    SpriteId manholeCoverMaxSpriteId;

    Entity* findEntityByType(EntityType type);
    void loadAssets();

    void onStart();
    void Update(InputManager& inputManager);
};


#endif //PUZZLE_GAME_ENGINE_GAME_H