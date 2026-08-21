cmake_minimum_required(VERSION 4.1)
project(puzzle_game_engine)

include(FetchContent)
FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

set(CMAKE_CXX_STANDARD 20)

include_directories(.)
include_directories(assets)
include_directories(game)
include_directories(runtime)
include_directories(scenes)
include_directories(systems)
include_directories(systems/InputManager)
include_directories(systems/Renderer)
include_directories(world)

add_executable(puzzle_game_engine
        main.cpp
        runtime/Runtime.cpp
        runtime/Runtime.h
        README.md
        systems/Renderer/Renderer.cpp
        systems/Renderer/Renderer.h
        game/game.cpp
        game/game.h
        world/entity.cpp
        world/entity.h
        world/MyCamera.cpp
        world/MyCamera.h
        world/GameColor.h
        systems/InputManager/InputManager.cpp
        systems/InputManager/InputManager.h
        world/EngineTypes.h
        systems/Collision/CollisionSystem.cpp
        systems/Collision/CollisionSystem.h
        systems/Animation/Sprite.cpp
        systems/Animation/Sprite.h
        systems/Animation/SpriteManager.cpp
        systems/Animation/SpriteManager.h
        systems/Animation/AnimationData.h
        systems/Animation/AnimationSystem.cpp
        systems/Animation/AnimationSystem.h
        systems/InventorySystem/Inventory.cpp
        systems/InventorySystem/Inventory.h
        game/GameAssets.cpp
        systems/Renderer/Tiling.cpp
        systems/Renderer/Tiling.h
        systems/Renderer/CharMapping.cpp
        systems/Renderer/CharMapping.h
        systems/Renderer/TilingSpecs.cpp
        systems/Dialogue/DialogueSystem.cpp
        systems/Dialogue/DialogueSystem.h
        systems/Interaction/InteractionSystem.cpp
        systems/Interaction/InteractionSystem.h
        systems/Puzzle/SlidingPuzzle/SlidingPuzzleSystem.cpp
        systems/Puzzle/SlidingPuzzle/SlidingPuzzleSystem.h
)

target_link_libraries(puzzle_game_engine PRIVATE raylib)
target_include_directories(puzzle_game_engine PRIVATE ${raylib_SOURCE_DIR}/src)
