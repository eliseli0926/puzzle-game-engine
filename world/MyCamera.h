//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_MYCAMERA_H
#define PUZZLE_GAME_ENGINE_MYCAMERA_H


struct MyCamera
{
    float x = 0;
    float y = 0;
    float speed = 1.0f;

    bool latch = true;
};


#endif //PUZZLE_GAME_ENGINE_MYCAMERA_H