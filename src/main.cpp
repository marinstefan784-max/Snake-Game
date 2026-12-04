#include <iostream>
#include "helper.hpp"
#include "game.hpp"
using namespace std;


// TODO: Progresive speed based on the score


int main()
{
    // Report startup in the console for simple diagnostics.
    cout << "Starting the game..." << endl;

    // Size the square window for the centered grid and create the rendering context.
    InitWindow(2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, "Retro Snake");

    // Use a fixed 60-frame loop for consistent rendering and input responsiveness.
    SetTargetFPS(60);

    // Create all persistent gameplay state before entering the event loop.
    Game game = Game();
    while (!WindowShouldClose())
    {
        // Begin a frame so all subsequent drawing calls render to the same frame.
        BeginDrawing();

        // P is handled independently of gameplay state so it can pause or resume.
        if (IsKeyPressed(KEY_P))
        {
            game.TogglePause();
        }

        // Update movement on a 200 ms timer to keep snake speed stable.
        if (eventTriggered(0.2))
        {
            game.Update();
        }

        // Accept direction changes only while the game is active.
        if (!game.isPaused && !game.isGameOver)
        {
            // Reject directions that would immediately reverse the snake.
            if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1)
            {
                game.snake.direction = {0, -1};
                game.running = true;
            }
            if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
            {
                game.snake.direction = {0, 1};
                game.running = true;
            }
            if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
            {
                game.snake.direction = {-1, 0};
                game.running = true;
            }
            if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
            {
                game.snake.direction = {1, 0};
                game.running = true;
            }
        }

        // Clear and fill the window with the primary game colors.
        ClearBackground(green);

        // Draw the border around the playable grid.
        DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10}, 5, darkGreen);

        // Show the title at the top of the window.
        DrawText("Retro Snake", offset - 5, 20, 40, darkGreen);

        // Keep scores visible during play and hide them behind the game-over dialog.
        if (!game.isGameOver)
        {
            DrawText(TextFormat("Score: %i", game.score), offset - 5, offset + cellSize * cellCount + 10, 40, darkGreen);
            const char* highScore = TextFormat("High Score: %i", game.highScore);
            int textSize = 40;
            int posX = offset + (cellCount * cellSize) - MeasureText(highScore, textSize);
            DrawText(highScore, posX, offset + cellSize * cellCount + 10, textSize, darkGreen);
        }

        // Add a checkerboard pattern to make individual grid cells easier to see.
        for (int y = 0; y < cellCount; y++)
        {
            for (int x = 0; x < cellCount; x++)
            {
                if ((x + y) % 2 == 0)
                {
                    DrawRectangle(offset + x * cellSize, offset + y * cellSize, cellSize, cellSize, Fade(darkGreen, 0.5f));
                }
            }
        }

        // Restart only after game over so accidental input cannot reset active play.
        if (game.isGameOver)
        {
            if (IsKeyPressed(KEY_SPACE))
            {
                game.ResetGame();
            }
        }

        // Draw the food, snake, and whichever status dialog is active.
        game.Draw();
        // Present the completed frame and continue the loop.
        EndDrawing();
    }

    // Release the Raylib window and return control to the operating system.
    CloseWindow();
    return 0;
}