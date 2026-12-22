#pragma once
#include "raylib.h"
#include <algorithm>


// these are the dimensions we decided on when laying out courses
// constexpr let the compiler know these before the game runs
constexpr int boardWidth = 500;
constexpr int boardHeight = 1040;


// This function is defined in multiple cpp files,
// inline lets those cpp files share the same function definition 
inline Camera2D boardCamera() 
{
    // decimal after division
    float width = static_cast<float>(GetScreenWidth());
    float height = static_cast<float>(GetScreenHeight());

    // Calculate how much the board can scale to fit each side of the window
    // use the smaller value so the width or the height dont get cut off
    float zoom = std::min(width / boardWidth, height / boardHeight);
    // zoom has to be positive
    if (zoom <= 0.0f) zoom = 1.0f;

    return {{width / 2, height / 2}, // centers the window
     {boardWidth / 2.0f, boardHeight / 2.0f}, // center of the board
     0.0f, // doesnt rotate
     zoom};
}