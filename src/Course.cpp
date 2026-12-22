#include "Course.h"
#include "raymath.h"
#include <algorithm>
namespace {
    // checks if a point is inside a polygon
    bool inside(const Polygon& points, Vector2 point) {
        bool found = false;
        for (size_t i = 0; i < points.size(); i++){
            Vector2 a = points[i];
            Vector2 b = points[(i+1) % points.size()];
            if ((a.y > point.y) != (b.y > point.y)) { // if this edge crosses the points row check which side the point is on
                float crossing = a.x + (point.y - a.y) * (b.x - a.x) / (b.y - a.y);
                if (point.x < crossing) found = !found; // flip inside or outside
            }
        }
        return found;
    }
    // fills a polygon row by row then draws the outline
    void drawShape(const Polygon& points, Color color, Color outline) {
        if (points.empty()) return;
        std::vector<float> crossings;
        for (int row = 80; row < 935; row++) {
            float y = row + .5f;
            crossings.clear();
            // find where the polygon edges cross this row
            for (size_t i = 0; i < points.size(); i++) {
                Vector2 a = points[i];
                Vector2 b = points[(i + 1) % points.size()];
                if ((a.y > y) != (b.y > y)) {
                    crossings.push_back(a.x + (y - a.y) * (b.x - a.x) / (b.y - a.y));
                }
            }
                std::sort(crossings.begin(), crossings.end());
                // fill between each pair of crossings
                for (size_t i = 0; i + 1 < crossings.size(); i += 2) {
                    DrawRectangleRec({crossings[i], float(row), crossings[i + 1] - crossings[i], 1}, color);
        
                }
        } // draw the border
                for (size_t i = 0; i < points.size(); i++){
                    DrawLineEx(points[i], points[(i+1) % points.size()], 4, outline);
                }
    }
            } 
            // bounces the ball off any wall edge it touches
            void Wall::bounce(Ball& ball) const {
                for (size_t i = 0; i < vertices.size(); i++) {
                    Vector2 a = vertices[i];
                    Vector2 edge = Vector2Subtract(vertices[(i+1) % vertices.size()], a);
                    float lengthSquared = Vector2LengthSqr(edge);
                    if (lengthSquared == 0) continue;
                    // find the closest point on this edge to the ball
                    float along = Vector2DotProduct(Vector2Subtract(ball.position, a), edge) / lengthSquared;
                    Vector2 nearest = Vector2Add(a, Vector2Scale(edge, std::clamp(along, 0.0f, 1.0f)));
                    Vector2 offset = Vector2Subtract(ball.position, nearest);
                    float distance = Vector2Length(offset);
                    if (distance >= ball.radius) continue; 

                    Vector2 away = distance > 0.0001f ? Vector2Scale(offset, 1 / distance)
                    :
                    Vector2Normalize(Vector2Negate(ball.velocity));
                    ball.position = Vector2Add(nearest, Vector2Scale(away, ball.radius +0.02f));
                    float inward = Vector2DotProduct(ball.velocity, away);
                    if (inward < 0){
                        ball.velocity = Vector2Subtract(ball.velocity, Vector2Scale(away, 1.8f * inward));
                    }
                }
                }
                void Course::update(Ball& ball, float seconds) {
                    if (!ball.isMoving() || ball.inHole) return;
                    shotAge += seconds;
                    bool wasOnPad = inside (pad, ball.position);
                    ball.update(seconds, inside(sand, ball.position) ? 560.0f : 180.0f);
                    for (int pass = 0; pass < 2; pass++) {
                        rail.bounce(ball);
                        for (const SolidObstacle& solid : obstacles) solid.bounce(ball);
                    }
                    if (shotAge < 10 && !wasOnPad && inside(pad, ball.position)) 
                        ball.velocity = Vector2ClampValue(Vector2Add(ball.velocity, Vector2Scale(boost, 235)), 0, 720);
                        for (const Bumper& bumper : bumpers) {
                            Vector2 offset = Vector2Subtract(ball.position, bumper.center);
                            float distance = Vector2Length(offset);
                            float touch = bumper.radius + ball.radius;
                            if (distance >= touch) continue;
                            Vector2 away = distance > 0.001f ? Vector2Scale(offset, 1 / distance) : Vector2{1, 0};
                            ball.position = Vector2Add(bumper.center, Vector2Scale(away, touch + 0.05f));
                            float speed = shotAge < 10 ? rng.getRandom(500.0f, 530.0f) : ball.getSpeed() * .75f;
                            ball.velocity = Vector2Scale(away, speed);
                        }
                    if (Vector2DistanceSqr(ball.position, hole) <= 11.0f * 11.0f && ball.getSpeed() < 100.0f) {
                        ball.position = hole;
                        ball.velocity = {0, 0};
                        ball.inHole = true;
    }
}
// returns starting position
Vector2 Course::getStart() const {
    return start;
}
const char* Course::getName() const { return name; }
void Course::beginShot() { shotAge = 0; }
// draws the course
void Course::draw() const {
    drawShape(rail.corners(), {49, 139, 95, 255}, LIGHTGRAY);
    drawShape(sand, {211, 178, 103, 255}, BEIGE);
    drawShape(pad, {109, 190, 154, 255}, DARKGREEN);
    // arrows on the boost pad
    for (int y = 100; y < 925; y+= 24){
        for (int x = 55; x < 450; x += 24) {
            Vector2 point = {float(x), float(y)};
            if (!inside(pad, point)) continue;
            Vector2 tip = {point.x, point.y + 5 * boost.y};
            DrawLineEx({point.x - 5, point.y}, tip, 2, DARKGREEN);
            DrawLineEx(tip, {point.x + 5, point.y}, 2, DARKGREEN);
        }
    }
    // obstacles
    for (const SolidObstacle& solid : obstacles) 
        drawShape(solid.corners(), BROWN, BEIGE);
        // bumpers
        for (const Bumper& b : bumpers) {
            DrawCircleV(b.center, b.radius, ORANGE);
            DrawCircleLinesV(b.center, b.radius - 4, MAROON);
            DrawCircleV(b.center, 4, MAROON);
        }
        DrawCircleLinesV(start, 11, RAYWHITE); // start marker
        DrawCircleV(hole, 11, BLACK); // hole
        // draw flag
        Vector2 top = {hole.x, hole.y - 26};
        DrawLineEx(hole, top, 2, RAYWHITE);
        DrawTriangle(top, {top.x, top.y + 12}, {top.x + 18, top.y + 5}, RED);

    


}