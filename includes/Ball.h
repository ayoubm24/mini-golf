#pragma once 
#include "raylib.h"

class Ball 
{
    public:
    Vector2 position; // x and y coordinates of ball
    Vector2 velocity; 
    float radius; // draws the ball and checks collision
    bool inHole; 

    Ball();
    void reset(Vector2 start); // places the ball at start, stops movement
    float getSpeed() const; // returns the balls speed
    bool isMoving() const; // checks if the ball is still moving

    void update(float seconds, float friction = 180.0f); // friciton to slow the ball down
    void draw(Color color = RAYWHITE) const; // draws the ball with RAYWHITE

};