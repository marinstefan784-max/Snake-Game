#ifndef FOOD_HPP_INCLUDED
#define FOOD_HPP_INCLUDED
#include <raylib.h>
#include <deque>

// Represents the food apple and controls where it can appear on the game grid.
class Food{
    public:
        // Grid position of the food, expressed in cell coordinates.
        Vector2 position;

        // Finds a valid starting position that does not overlap the snake.
        Food(std::deque<Vector2> snakeBody);;

        // Draws the food as a small illustrated apple.
        void Draw();

        // Selects a random cell within the boundaries of the game grid.
        Vector2 generateRandomCell();

        // Finds a random cell that is not occupied by any segment of the snake.
        Vector2 generateRandomPos(std::deque<Vector2> snakeBody);
};
#endif //FOOD_HPP_INCLUDED
