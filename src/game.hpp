#ifndef GAME_HPP_INCLUDED
#define GAME_HPP_INCLUDED

#include "snake.hpp"
#include "food.hpp"
#include <fstream>

// Coordinates the snake, food, score, pause state, collisions, and persistent high score.
class Game{
    public:
        // Snake controlled by the player.
        Snake snake = Snake();

        // Food target currently placed on the grid.
        Food food = Food(snake.body);

        // Indicates whether normal game updates should be processed.
        bool running = true;

        // Number of food items collected in the current game.
        int score = 0;

        // Highest score loaded from disk and updated during play.
        int highScore = 0;

        // Indicates that the player lost and the game-over dialog should be shown.
        bool isGameOver = false;

        // Indicates that movement and collision updates are temporarily suspended.
        bool isPaused = false;

        // Constructs the game and restores the saved high score.
        Game();

        // Toggles pause mode unless the game is over.
        void TogglePause();

        // Draws the food, snake, and the active game dialog.
        void Draw();

        // Advances gameplay by moving the snake and checking collisions.
        void Update();

        // Gives the snake a segment and updates the score when food is eaten.
        void checkCollisionWithFood();

        // Ends the game when the snake reaches the grid boundaries.
        void checkCollisionwithEdges();

        // Records that the game has ended and stops movement.
        void gameOver();

        // Restores the starting snake and score for a new round.
        void ResetGame();

        // Ends the game when the head collides with the snake's body.
        void checkCollisionWithTail();

        // Displays the final score and restart prompt.
        void DrawGameOverDialog();

        // Displays the pause title and continuation prompt.
        void DrawPauseDialog();
    private:
        // Reads the high score from persistent storage.
        void LoadHighScore();

        // Writes a new high score to persistent storage.
        void SaveHighScore();
};
#endif //GAME_HPP_INCLUDED
