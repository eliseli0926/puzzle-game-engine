cmake_minimum_required(VERSION 4.1)
project(puzzle_game_engine)

include(FetchContent)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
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
        world/world.cpp
        world/world.h
        world/entity.cpp
        world/entity.h
        world/MyCamera.cpp
        world/MyCamera.h
        world/EntityId.h
        world/GameColor.h
        systems/InputManager/InputManager.cpp
        systems/InputManager/InputManager.h
        world/EntityTypes.h
        systems/Collision/CollisionSystem.cpp
        systems/Collision/CollisionSystem.h)

target_link_libraries(puzzle_game_engine PRIVATE raylib)
target_include_directories(puzzle_game_engine PRIVATE ${RAYLIB_ROOT}/src)
