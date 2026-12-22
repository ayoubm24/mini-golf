#pragma once 
#include "Ball.h"
#include <vector>
#include "rng.h"
#include <initializer_list>

using Polygon = std::vector<Vector2>; // polygon is a nick name for a list of points, connects the points to get a shape
// a wall the ball can bounce off
class Wall {
    public: 
    Wall() = default; // empty wall
    Wall(std::initializer_list<Vector2> points) : vertices(points) {} // make a wall from a list of points
    void bounce(Ball& ball) const; // bounce the ball if it hits wall
    const Polygon& corners() const {return vertices; }; // get the walls points
    private: 
    Polygon vertices; // the walls points
};
// a block on the course, works like a wall
class SolidObstacle : public Wall {
    using Wall::Wall;
};
// one mini golf level
class Course {
private:
// round thing that knocks ball away
    struct Bumper {Vector2 center; float radius;};
    Rng rng; // makes random numbers
    Wall rail; // the outside walls
    std::vector<SolidObstacle> obstacles; // blocks inside the course
    std::vector<Bumper> bumpers; // all the bumpers
    Polygon pad, sand; // pad speeds the ball up, sand slows it down
    Vector2 boost{}; // which way the pad pushes
    Vector2 start{}, hole{}; // where the ball starts and the hole is
    const char* name = " "; // name of the course
    float shotAge = 0; // seconds since the shot started

public:
    void load(int holeIndex); // build level
    void loadPractice(); // build practice level
    Vector2 getStart() const; // returns back to start 
    void update(Ball& ball, float seconds); // keeps balls inside boundaries and checks if it made it to the hole
    void draw() const; // draws course
    const char* getName() const; // get course name
    void beginShot(); // restarts shot timer
};