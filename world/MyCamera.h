//
// Created by Elise Li on 2026/5/29.
//

#ifndef PUZZLE_GAME_ENGINE_MYCAMERA_H
#define PUZZLE_GAME_ENGINE_MYCAMERA_H


struct MyCamera
{
    float x = 0;
    float y = 0;
    float speed = 0.5;

    bool latch = false;
};


#endif //PUZZLE_GAME_ENGINE_MYCAMERA_H