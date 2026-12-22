#include "Ball.h"
#include <cmath>


Ball::Ball() // set ball's size and starting position
{
    radius = 7.0f;
    reset({0.0f, 0.0f});
}

// place the ball at the position passed in as start
// the same function can put the ball on a new tee or restart practice
void Ball::reset(Vector2 start) 
{
    position = start;
    velocity = {0.0f, 0.0f};
    inHole = false;
}

// use pythagorean therom to combine x and y into one speed
float Ball::getSpeed() const
{
    return std::sqrt
    (
        velocity.x * velocity.x +
        velocity.y * velocity.y
    );
}

// shotcontrols uses this check to allow aiming once the ball fully stops
bool Ball::isMoving() const
{
    return getSpeed() > 0.0f;
}

// move the ball for the given number of seconds and slow it down
// course can pass in different friction values for sand for example
void Ball::update(float seconds, float friction)
{
    // a stationary ball or one not in the hole doesnt need a movement update
    // makes sure the speed is above 0 when we divide later
    if (inHole || !isMoving())
    {
        return;
    }
    // velocity is measured per second so muliplying by seconds gives
    // the disance the ball moves 
    position.x += velocity.x * seconds;
    position.y += velocity.y * seconds;

    float speed = getSpeed();
    float newSpeed = speed - friction * seconds;

    // stop the ball if its moving slowly enough
    if (newSpeed < 5.0f)
    {
        velocity = {0.0f, 0.0f};
    }
    else {
        // scale x and y by the same ratio
        // this lowers the speed while keeping the ball in the same direction
        velocity.x *= newSpeed / speed;
        velocity.y *= newSpeed / speed;
    }
}
// draw the ball in the color passed in by the user in game
void Ball::draw(Color color) const
{
    // once the ball gets in the hole, stop drawing it
    if (inHole) {
    return;
    }   
        // draw the shadow first so the ball appears on top of it
        DrawCircleV({position.x + 1, position.y + 2}, radius + 1, DARKGRAY);
        DrawCircleV(position, radius, color);
        // a small white circle on the ball gives the ball a highlight
        DrawCircleV({position.x - 2, position.y - 2}, 2, WHITE);
}


