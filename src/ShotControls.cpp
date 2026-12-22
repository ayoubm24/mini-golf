#include "shotcontrols.h"
#include "PortraitView.h"
#include "raymath.h"
#include <cmath>

namespace { // namespace keeps these helpers only in this cpp file
    constexpr float maxDrag = 120.0f; // full power drag is 120 board units

    // the mouse gives a position in window pixels, the balls posiiton is in board coords
    // we convert the mouse so that they use the same scale
    Vector2 boardMouse()
    {
        return GetScreenToWorld2D(GetMousePosition(), boardCamera());
    }
}
// update() and draw() use this so the arrow shows
// the same shot that launches
Vector2 ShotControls::getDrag() const {
    Vector2 mouse = boardMouse();
    Vector2 drag;

    // anchor is where they first click, the mouse can keep moving 
    // subtracting the mouse position form anchor points the shot
    // opposite (drag left, points right)
    drag.x = anchor.x - mouse.x;
    drag.y = anchor.y - mouse.y;

    // use pythargorean theorem to get the total drag length
    float length = std::sqrt(drag.x * drag.x + drag.y * drag.y);

    if (length > maxDrag)
    {
        // pulling past 120 keeps the shot at full power
        // if the drag is too long, shrink the x and y by the same %
        // this caps the shot power
        float scale = maxDrag / length;
        drag.x = drag.x * scale;
        drag.y = drag.y * scale;
    }

    return drag;
}
// the game calls this each frame, Ball& gives the actual ball, 
// setting ball.velocity makes it move
bool ShotControls::update(Ball& ball) 
{
    // a moving or made ball cant take another shot
    // right click cancels your aiming
    if (ball.inHole || ball.isMoving() || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
    {
        aiming = false;
        return false;
    }
    // pressed is true only on the frame the button goes down
    // this way the anchor is saved once and stays there during dragging
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(boardMouse(), ball.position, ball.radius + 8))
    {
        anchor = boardMouse();
        aiming = true;
    }
    // wait until the player releases the left button after aiming
    // while held down, draw() keeps showing aiming
    if (!aiming || !IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        return false;
    }

        aiming = false;
        Vector2 drag = getDrag();
    
    if (Vector2LengthSqr(drag) < 16)
    {
        return false;
    }
        // multiply the drag by 5.75 to give the ball its starting velocity
        // returning true tells the game to count one stroke
        ball.velocity = Vector2Scale(drag, 5.75f);
        return true;
    }

    void ShotControls::draw(const Ball& ball) const 
    {
        // only show the arrow and power bar when player is aiming
        if (!aiming)
        {
        return;
        }

        // read the mouse again so the arrow follows the drag
        // divide by maxDrag to get the power between 0 and 1
        Vector2 drag = getDrag();
        float power = Vector2Length(drag) / maxDrag;

        // hide the arrow when the player barely moves the mouse
            if (power > 0.01f)
            {
               // keep the shot direction and make the vector 1 unit long
               // this lets us choose arrow length based on power
                Vector2 direction = Vector2Normalize(drag);
                float arrowLength = 18.0f + 32.0f * power;

                // start at the ball and move forward to find the tip
                Vector2 tip = {
                    ball.position.x + direction.x * arrowLength,
                    ball.position.y + direction.y * arrowLength
                };
                
                // move 8 units back to find middle of arrowhead
                Vector2 base = {
                    tip.x - direction.x * 8.0f,
                    tip.y - direction.y * 8.0f
                };

                // swap x abd y and flip one sign to turn the vector 90 degrees
                // add or subtract it to put a point 4 units on other side of base
                Vector2 side = {-direction.y * 4.0f, direction.x * 4.0f};
                Vector2 left = {base.x + side.x, base.y + side.y};
                Vector2 right = {base.x - side.x, base.y - side.y};
                // draw the main line and two sides of arrow head
                DrawLineEx(ball.position, tip, 3, YELLOW);
                DrawLineEx(tip, left, 3, YELLOW);
                DrawLineEx(tip, right, 3, YELLOW);
            }
            // draw the full gray bar, then cover part of it with YELLOW
            // at half power, the yellow part is 60 units wide
            DrawRectangle(108, 951, 120, 14, DARKGRAY);
            // DrawRectangle needs the width as the whole number
            DrawRectangle(108, 951, static_cast<int>(maxDrag * power), 14, YELLOW);

    }