#include "food.hpp"
#include "helper.hpp"

// Initialize the food by selecting a cell that does not overlap the initial snake.
Food::Food(std::deque<Vector2> snakeBody){
    position = generateRandomPos(snakeBody);
}

// Render the apple as overlapping circles plus a stem and leaf.
void Food::Draw(){
    // Convert the grid position to its top-left pixel coordinate.
    float px = offset + position.x * cellSize;
    float py = offset + position.y * cellSize;
    float half = cellSize / 2.0f;

    // Use local colors to give the food a simple illustrated appearance.
    Color appleRed = {215, 38, 38, 255};
    Color stemBrown = {105, 60, 25, 255};
    Color leafGreen = {50, 145, 45, 255};
    Color shine = {255, 190, 190, 255};

    // Draw the apple body and highlight for a recognizable circular shape.
    DrawCircleV({px+half-3.5f, py+half+2.0f}, 8.5f, appleRed);
    DrawCircleV({px+half+3.5f, py+half+2.0f}, 8.5f, appleRed);
    DrawCircleV({px+half, py+half+4.5f}, 7.0f, appleRed);

    // Add the stem and leaf above the fruit.
    DrawRectangle((int)(px+half-1.5f), (int)(py+3), 3, 6, stemBrown);
    DrawEllipse((int)(px+half+5), (int)(py+6), 4.5f, 2.5f, leafGreen);

    DrawCircleV({px+half-5.5f, py+half-1.0f}, 2.0f, shine);
}

// Generate a uniform random grid cell within the configured playfield.
Vector2 Food:: generateRandomCell(){
    float x = GetRandomValue(0, cellCount - 1);
    float y = GetRandomValue(0, cellCount - 1);
    return Vector2{x,y};
}

// Keep generating positions until one is guaranteed not to overlap the snake.
Vector2 Food::generateRandomPos(std::deque<Vector2> snakeBody){
    Vector2 position = generateRandomCell();
    while(elementInDeck(position, snakeBody)){
        position = generateRandomCell();
    }
    return position;
}
