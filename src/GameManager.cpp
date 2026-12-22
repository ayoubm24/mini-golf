#include "GameManager.h"
#include "PortraitView.h"
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iomanip>

namespace {

    constexpr Color background{25, 38, 35, 255};
    constexpr Color playerColors[] = {RAYWHITE, SKYBLUE};

    constexpr const char* menuLabels[] = {
        "1 Singleplayer",
        "2 Multiplayer",
        "3 How to play",
        "4 Practice mode"
    };

    constexpr int menuKeys[] = {
        KEY_ONE, KEY_TWO, KEY_THREE, KEY_FOUR
    };

    // Input and drawing use these same rectangles in board coordinates.
    Rectangle menuButton(int option) {
        return {65, float(405 + option * 86), 370, 60};
    }

    // Use one record for "Alex" and "alex" while displaying what the player typed.
    std::string nameKey(std::string name) {
        for (char& letter : name) {
            if (letter >= 'A' && letter <= 'Z') {
                letter += 'a' - 'A';
            }
        }
        return name;
    }
}

// The results screen borrows a pointer into the map.
// nullptr means no record.
const int* Game::findBest(const std::string& name) const {
    auto record = bestScores.find(nameKey(name));

    return record == bestScores.end()
    ? nullptr: &record->second;
}

// Read the named records when starting a round.
void Game::loadBests() {
    bestScores.clear();

    std::ifstream file("personal_bests.txt");

    std::string key;
    int total;

    while (file >> std::quoted(key) >> total) {
        if (!key.empty() && total > 0) {
            bestScores[key] = total;
        }
    }
}

//Save a whole new file before replacing the previous successful save.
bool Game::saveBests() {
    loadBests();

    auto next = bestScores;
    bool changed = false;

    for (int player = 0; player < playerCount; ++player) {
        const int* oldBest = findBest(names[player]);

        if (oldBest == nullptr || strokes[player] < *oldBest) {
            next [nameKey(names[player])] = strokes[player];
            changed = true;
        }
    }

    if (!changed) {
        return true;
    }

    std::ofstream file("personal_bests.tmp");

    for (const auto& [name, total] : next) {
        file << std::quoted(name) << ' ' << total << '\n';
    }

    file.close();

    if (!file || std::rename("personal_bests.tmp", "personal_bests.txt") != 0) {
        return false;
    }

    bestScores = std::move(next);

    return true;
}

//Read the name typed on the setup screen.
void Game::readName() {
    std::string& entry = names[nameSlot];

    for (int ch = GetCharPressed(); ch != 0; ch = GetCharPressed()) {
        if (ch >= 32 && ch <= 126 &&
        entry.size() < 18 &&
        (ch != ' ' || !entry.empty())) {

            entry += static_cast<char>(ch);
            nameTaken = false;
        }
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !entry.empty()) {
        entry.pop_back();
        nameTaken = false;
    }

    if (!IsKeyPressed(KEY_ENTER)) {
        return;
    }

    while (!entry.empty() && entry.back() == ' ') {
        entry.pop_back();
    }

    if (entry.empty()) {
        return;
    }

    nameTaken = nameSlot == 1 &&
                nameKey(entry) == nameKey(names[0]);
    
    if (nameTaken) {
        return;
    }

    ++nameSlot;

    if (nameSlot == playerCount) {
        startHole();
    }
}

// Both balls share the tee, but each keeps its own position after a shot.
void Game::startHole() {
    course.load(holeIndex);

    for (Ball& ball : balls) {
        ball.reset(course.getStart());
    }

    active = holeIndex % playerCount;

    controls = ShotControls();

    state = PLAYING;
}

// Open the practice tee directly. R uses the same setup to start over.
void Game::startPractice() {
    course.loadPractice();

    active = 0;
    strokes[0] = 0;

    balls[0].reset(course.getStart());

    controls = ShotControls();

    shotInProgress = false;

    state = PRACTICE;
}

// After a shot stops, pick the next golfer who still has to finish this hole.
void Game::finishShot() {
    shotInProgress = false;

    // Practice stays on one hole and never enters the score-saving branch.
    if (state == PRACTICE) {
        return;
    }

    for (int offset = 1; offset <= playerCount; ++offset) {
        int next = (active + offset) % playerCount;

        if (!balls[next].inHole) {
            active = next;
            return;
        }
    }

    if (holeIndex < 2) {
        ++holeIndex;
        startHole();
    }
    else {
        saveFailed = !saveBests();
        state = RESULTS;
    }
}

// Update the current screen and handle gameplay.
// seconds is the time since the previous frame
void Game::update(float seconds) {
    if (state == MENU) {
        int choice = IsKeyPressed(KEY_ENTER) ? 0 : -1;

        Vector2 mouse = GetScreenToWorld2D(
            GetMousePosition(),
            boardCamera()
        );

        for (int i = 0; i < 4; ++i) {

            if (IsKeyPressed(menuKeys[i]) ||
            (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, menuButton(i)))) {

                choice = i;
                break;
            }
        }

        if (choice == 2) {
            state = INSTRUCTIONS;
        }
        else if (choice == 3) {
            startPractice();
        }
        else if (choice >= 0) {

            playerCount = choice + 1;

            names = {};
            strokes = {};

            holeIndex = nameSlot = 0;

            shotInProgress = false;
            nameTaken = false;
            saveFailed = false;

            loadBests();
            
            state = ENTER_NAMES;
        }

        return;
    }

    if (state == INSTRUCTIONS) {

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_M)) {
            state = MENU;
        }

        return;
    }

    if (state == PRACTICE) {

        if (IsKeyPressed(KEY_M)) {
            state = MENU;
            return;
        }

        if (IsKeyPressed(KEY_R)) {
            startPractice();
            return;
        }
    }

    if (state == ENTER_NAMES) {
        readName();
        return;
    }

    if (state == RESULTS) {

        if (IsKeyPressed(KEY_ENTER)) {
            state = MENU;
        }

        return;
    }

    Ball& ball = balls[active];

    // ShotControls returns true only on a valid launch.
    // A drag or cancelled shot cannot add a stroke.
    if (!shotInProgress && controls.update(ball)) {

        ++strokes[active];

        shotInProgress = true;

        course.beginShot();
    }

    // Limit long frame delays.
    seconds = std::min(seconds, 0.05f);

    // Move the ball in small physics steps.
    while (shotInProgress && seconds > 0.0f) {

        float step = std::min(seconds, 1.0f / 240.0f);

        course.update(ball, step);

        seconds -= step;

        if (!ball.isMoving()) {
            finishShot();
        }
    }
}


// Draw the active screen without changing the game state
void Game::draw() const {

    DrawRectangle(
        0, 0,
        boardWidth,
        boardHeight,
        background
    );

    if (state == MENU) {
        DrawText(
            "MINI GOLF",
            68, 200, 64, RAYWHITE
        );

        DrawText(
            "Star / Cross / Sand",
            70, 290, 24, LIGHTGRAY
        );

        Vector2 mouse = GetScreenToWorld2D(
            GetMousePosition(),
            boardCamera()
        );

        for (int i = 0; i < 4; ++i) {

            Rectangle box = menuButton(i);

            DrawRectangleRec(
                box,
                CheckCollisionPointRec(mouse, box)
                ? DARKGREEN
                : Color{38, 66, 58, 255}
            );

            DrawText(
                menuLabels[i],
                int(box.x + 18),
                int(box.y + 15),
                26,
                RAYWHITE
            );
        }

        DrawText(
            "Esc to quit",
            70, 900, 22, LIGHTGRAY
        );
    }

    else if (state == INSTRUCTIONS) {

        DrawText(
            "HOW TO PLAY",
            48, 180, 44, RAYWHITE
        );

        DrawText(
            "AIM AND SHOOT",
            50, 315, 24, YELLOW
        );

        DrawText(
            "Click the ball and drag back .\nRelease to shoot. Right-click cancels.",
            50, 355, 20, RAYWHITE
        );

        DrawText(
            "COMPLETE THE HOLE",
            50, 463, 24, YELLOW
        );

        DrawText(
            "Tap the ball into the cup. \nA fast shot rolls over it.",
            50, 503, 20, RAYWHITE
        );

        DrawText(
            "WIN THE ROUND",
            50, 611, 24, YELLOW
        );

        DrawText(
            "Fewest strokes over three holes wins. \nIn multiplayer, take turns on one device.",
            50, 651, 20, RAYWHITE
        );

        DrawText(
            "Press Enter or M for the menu",
            50, 850, 22, SKYBLUE
        );
    }

    else if (state == ENTER_NAMES) {

        DrawText(
            TextFormat("Player %i name", nameSlot + 1),
            52, 290, 36, RAYWHITE
        );

        DrawRectangle(
            52, 350, 396, 54, DARKGREEN
        );

        DrawText(
            names[nameSlot].c_str(),
            64, 366, 22, YELLOW
        );

        DrawText(
            "Enter to continue",
            52, 430, 22, LIGHTGRAY
        );

        if (nameTaken) {
            DrawText(
                "Choose a different name.",
                52, 474, 22, ORANGE
            );
        }
    }
    else if (state == PLAYING || state == PRACTICE) {

        bool practice = state == PRACTICE;

        if (practice) {

            DrawText(
                course.getName(),
                30, 14, 28, RAYWHITE
            );

            DrawText(
                TextFormat("%i strokes", strokes[0]),
                30, 51, 20, RAYWHITE
            );
        }
        else {

            DrawText(
                TextFormat("%i/3 %s",
                holeIndex + 1,
                course.getName()),
                30, 14, 28, RAYWHITE
            );

            DrawText(
                TextFormat("%s / %i strokes",
                names[active].c_str(),
                strokes[active]),
                30, 51, 20, playerColors[active]
            );
        }

        course.draw();

        // Draw the inactive ball first.
        if (!practice && playerCount == 2) {
            balls[1 - active].draw(playerColors[1 - active]);
        }

        controls.draw(balls[active]);

        balls[active].draw(playerColors[active]);

        DrawText(
            "Power",
            30, 947, 20, RAYWHITE
        );

        if (practice && balls[0].inHole) {
            DrawText(
                "Hole complete",
                270, 947, 20, YELLOW
            );
        }

        const char* hint = practice 
        ? "R Restart  M Menu"
        : "Drag back and release. Right-click cancels.";

        DrawText(
            hint,
            30, 986, 18, LIGHTGRAY
        );
    }
        else {
            DrawText(
                "FINAL SCORECARD",
                38, 156, 40, RAYWHITE
            );

            if (playerCount == 2) {
                int winner = strokes[0] < strokes[1] ? 0 : 1;

                const char* result =
                strokes[0] == strokes[1]
                ? "Tie game"
                : TextFormat("%s wins", names[winner].c_str());

                DrawText(
                    result,
                    40, 231, 19, YELLOW
                );
        }

        for (int player = 0; player < playerCount; ++player) {

            int y = 320 + player * 132;

            DrawText(
                TextFormat("%s / %i strokes",
                names[player].c_str(),
                strokes[player]),
                42, y, 22, playerColors[player]
            );

            const int* best = findBest(names[player]);

            DrawText(
                best? TextFormat("Personal best: %i", *best)
                : "No saved best yet",
                42, y + 35, 20, LIGHTGRAY
            );
        }

        if (saveFailed) {
            DrawText(
                "Could not save personal bests.",
                42, 630, 21, ORANGE
            );
        }

        DrawText(
            "Enter to return to the menu",
            42, 790, 24, YELLOW
        );
    }
}