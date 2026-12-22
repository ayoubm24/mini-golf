/// @file game.cpp
/// @brief Mini Golf entry point and main loop

#include "GameManager.h"
#include "PortraitView.h"

int main() {

    // Configure the window 
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // Create the window before using drawing functions.
    InitWindow(960, 620, "Mini Golf");

    if (!IsWindowReady()) {
        return 1;
    }

    SetWindowSize(480, 360);

    // Set frame rate
    SetTargetFPS(60);

    // Create the game object
    Game game;

    // Main game loop
    while (!WindowShouldClose()) {

        // Update game logic
        game.update(GetFrameTime());

        // Begin drawing
        BeginDrawing();

        ClearBackground(Color{13, 22, 19, 255});

        // Apply portrait board camera
        BeginMode2D(boardCamera());

        // Draw the game
        game.draw();

        EndMode2D();

        // Finish drawing
        EndDrawing();
    }

    CloseWindow();
    
    return 0;
}