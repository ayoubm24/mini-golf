#pragma once
#include "Ball.h"

class ShotControls {
    private: 
    bool aiming = false; // is the player preparing a shot?
    Vector2 anchor{}; // saves where the player clicks on the board, stays fixed, {} makes x and y = 0
    Vector2 getDrag() const; // compares the mouse posiiton and anchor, returns shot direction and drag

    public:
    // handles clicking, dragging, releasing the mouse
    // Ball& gives the actual ball, so it can set its velocity
    // returns true when the player shoots, and counts a stroke
    bool update(Ball& ball);

    // draws the aiming arrow and power bar while aiming
    // const Ball& lets the function read the Ball
    void draw(const Ball& ball) const;
};