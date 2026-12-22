#pragma once
#include "Course.h"
#include "shotcontrols.h"
#include "Ball.h"

#include <array>
#include <map>
#include <string>

class Game {

private:
// Identify which screen is currently active
    enum State { MENU, INSTRUCTIONS, ENTER_NAMES, PLAYING, PRACTICE, RESULTS };

    State state = MENU;

// Objects used to run the practice hole
    Course course;
    ShotControls controls;
    
// Support for two players
std::array<Ball, 2> balls;
std::array<std::string, 2> names;
std::array<int, 2> strokes{};

// Games progress
int playerCount = 1;
int active = 0;
int holeIndex = 0;
int nameSlot = 0;

// Game status
bool shotInProgress = false;
bool nameTaken = false;
bool saveFailed = false;

// Store each player's best score
std::map<std::string, int> bestScores;

// Helper functions
void startHole();
void startPractice();
void finishShot();
void readName();
void loadBests();
bool saveBests();

const int* findBest(const std::string& name) const;

public:
    void update(float seconds);
    void draw() const;
};