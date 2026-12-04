#include "game.hpp"

// Load persisted progress before the game begins using it.
Game::Game(){
    LoadHighScore();
}

// Switching pause state must not allow paused mode after a lost round.
void Game::TogglePause(){
    if(!isGameOver){
        isPaused = !isPaused;
    }
}

// Keep the active world visible while overlaying any end or pause state.
void Game:: Draw(){
    food.Draw();
    snake.Draw();
    if(isGameOver){
        DrawGameOverDialog();
    }else if(isPaused){
        DrawPauseDialog();
    }
}

// Advance gameplay only while running, then check all relevant interactions.
void Game::Update(){
    if(running && !isPaused){
        // Preview the next head location to end the game before an invalid move.
        Vector2 nextHead = Vector2Add(snake.body[0], snake.direction);
        if(nextHead.x < 0 || nextHead.x >= cellCount || nextHead.y < 0 || nextHead.y >= cellCount){
            gameOver();
            return ;
        }
        // Stop immediately if the preview would enter the current snake body.
        if(elementInDeck(nextHead, snake.body)){
            gameOver();
            return ;
        }
        // Commit the movement, then validate food and every collision surface.
        snake.Update();
        checkCollisionWithFood();
        checkCollisionwithEdges();
        checkCollisionWithTail();
    }         
}

// Consume collected food, relocate it safely, and preserve new best scores.
void Game::checkCollisionWithFood(){
    if(Vector2Equals(snake.body[0], food.position)){
        // Move the apple away from the new snake position before the next frame.
        food.position = food.generateRandomPos(snake.body);
        // Signal the snake update to retain the tail and grow by one segment.
        snake.addSegment = true;
        score++;
        if(score > highScore){
            highScore = score;
            SaveHighScore();
        }
    }
}

// Retain this explicit edge check for positions that leave the logical grid.
void Game::checkCollisionwithEdges(){
    if(snake.body[0].x == cellCount || snake.body[0].x == -1){
        gameOver();
    }
    if(snake.body[0].y == cellCount || snake.body[0].y == -1){
        gameOver();
    }
}

// Centralize the terminal state so drawing and update logic stop consistently.
void Game::gameOver(){
    isGameOver = true;
    running = false;
}

// Prepare a fresh round while retaining the high score and dialog-safe state.
void Game::ResetGame(){
    // Restore the initial three-segment snake and movement direction.
    snake.Reset();
    // Place food in the grid without overlapping the reset snake.
    food.position = food.generateRandomPos(snake.body);
    score = 0;
    isGameOver= false;
    running = true;
}

// Remove the head because the head naturally overlaps the headless body check.
void Game::checkCollisionWithTail(){
    std::deque<Vector2> headlessBody = snake.body;
    headlessBody.pop_front();
    if(elementInDeck(snake.body[0], headlessBody)){
        gameOver();
    }
}

// Center a compact modal and present final and restart information.
void Game::DrawGameOverDialog(){
    // Read window dimensions so the dialog remains centered after resizing.
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    Color brightRed = {255, 85, 85, 255};

    // Define one rectangular area and use its edges for text alignment.
    int boxW = 460;
    int boxH = 230;
    int boxX = (screenW - boxW) / 2;
    int boxY = (screenH - boxH) / 2;
    DrawRectangle(boxX, boxY, boxW, boxH, blue);
    DrawRectangleLinesEx({(float)boxX, (float)boxY, (float)boxW, (float)boxH}, 4, BLACK);

    // Draw the title with a slight highlight offset for emphasis.
    const char* msg = "GAME OVER";
    int fontSize = 42;
    int titleX = boxX + (boxW - MeasureText(msg, fontSize)) / 2;
    int titleY = boxY + 62;
    DrawText(msg, titleX, titleY, fontSize, red);
    DrawText(msg, titleX+1, titleY, fontSize, brightRed);

    // Format live score values with Raylib so the dialog updates every frame.
    const char* scoreText = TextFormat("Final Score: %i", score);
    int scoreSize = 28;
    int scoreX = boxX + (boxW - MeasureText(scoreText, scoreSize)) / 2;
    DrawText(scoreText, scoreX, boxY + 122, scoreSize, white);

    const char* highText = TextFormat("High Score: %i", highScore);
    int highSize = 26;
    int highX = boxX + (boxW - MeasureText(highText, highSize)) / 2;
    DrawText(highText, highX, boxY + 160, highSize, white);

    // Tell the player the exact key needed to start the next round.
    const char* hint = "Press SPACE to restart";
    int hintSize = 20;
    int hintX = boxX + (boxW - MeasureText(hint, hintSize)) / 2;
    DrawText(hint, hintX, boxY + 200, hintSize, white);
}

// Center a smaller modal while normal rendering remains paused behind it.
void Game::DrawPauseDialog(){
    // Size and locate the box from the current window dimensions.
    int boxW = 420;
    int boxH = 170;
    int boxX = (GetScreenWidth() - boxW) / 2;
    int boxY = (GetScreenHeight() - boxH) / 2;

    DrawRectangle(boxX, boxY, boxW, boxH, blue);
    DrawRectangleLinesEx({(float)boxX, (float)boxY, (float)boxW, (float)boxH}, 4, BLACK);

    // Display the title and resume control hint inside the modal.
    const char* title = "PAUSED";
    int titleSize = 40;
    int titleX = boxX + (boxW - MeasureText(title, titleSize)) / 2;
    DrawText(title, titleX, boxY + 35, titleSize, white);
    DrawText(title, titleX + 1, boxY + 35, titleSize, white);

    const char* hint = "Press P to continue";
    int hintSize = 20;
    int hintX = boxX + (boxW - MeasureText(hint, hintSize)) / 2;
    DrawText(hint, hintX, boxY + 110, hintSize, white);
}

// Restore the previous best score when the game object is constructed.
void Game::LoadHighScore(){
    // Lowercase lookup is attempted as written for compatibility with existing files.
    std::ifstream inFile("Highscore.txt");
    if(inFile.is_open()){
        inFile >> highScore;
        inFile.close();
    }
}

// Persist the high score using the capitalized filename used by the save file.
void Game::SaveHighScore(){
    std::ofstream outFile("Highscore.txt");
    if(outFile.is_open()){
        outFile << "High Score: " << highScore;
        outFile.close();
    }
}