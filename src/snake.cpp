#include "snake.hpp"

// Draw each segment with a head, tail, and correctly joined body shape.
void Snake::Draw(){
    // Pixel coordinates are derived independently for every logical grid segment.
    float half = cellSize / 2.0f;
    for(unsigned int i = 0; i < body.size(); i++){
        float x = offset + body[i].x*cellSize;
        float y = offset + body[i].y*cellSize;
        if(i == 0){
            // The neck direction determines which side of the head receives its eyes.
            Vector2 toNeck = Vector2Subtract(body[1], body[0]);
            DrawCircleV({x+half, y+half}, half, blue);
            DrawRoundedEnd(toNeck, x, y);
            float eyeOffset = cellSize * 0.22f;
            float eyeRadius = cellSize * 0.12f;
            Vector2 eye1, eye2;
            if(direction.x == 1){
                eye1 = {x + half + eyeOffset, y + half - eyeOffset};
                eye2 = {x + half + eyeOffset, y + half + eyeOffset};
            }else if(direction.x ==-1){
                eye1 = {x + half - eyeOffset, y + half - eyeOffset};
                eye2 = {x + half - eyeOffset, y + half + eyeOffset};
            }else if(direction.y == -1){
                eye1 = {x + half - eyeOffset, y + half - eyeOffset};
                eye2 = {x + half + eyeOffset, y + half - eyeOffset};
            }else{
                eye1 = {x + half - eyeOffset, y + half + eyeOffset};
                eye2 = {x + half + eyeOffset, y + half + eyeOffset};
            }
            // Place both visible eyes according to the current head direction.
            DrawCircleV(eye1, eyeRadius, white);
            DrawCircleV(eye2, eyeRadius, white);
        }else if (i == body.size()-1){
            // Round the tail toward the segment immediately before it.
            Vector2 toPrev = Vector2Subtract(body[i-1], body[i]);
            DrawCircleV({x+half, y+half}, half, blue);
            DrawRoundedEnd(toPrev, x, y);
        }else{
            // Straight joints use rectangles; turns use circles and rounded extensions.
            Vector2 toPrev = Vector2Subtract(body[i-1], body[i]);                  
            Vector2 toNext = Vector2Subtract(body[i+1], body[i]);
            if(toPrev.x + toNext.x == 0 && toPrev.y + toNext.y == 0){
                DrawRectangle(x, y, cellSize, cellSize, blue);
            }else{
                DrawCircleV({x+half, y+half}, half, blue);
                DrawRoundedEnd(toPrev, x, y);
                DrawRoundedEnd(toNext, x, y);
            }
        }
    }
}

// Apply a buffered turn, move forward one grid cell, and conditionally grow.
void Snake::Update(){
    // Use a queued direction when available to avoid multiple unsafe turns in one tick.
    if(!dirQueue.empty()){
        direction = dirQueue.front();
        dirQueue.pop();
    }
    // Insert the new head location first so body drawing and collision use it immediately.
    body.push_front(Vector2Add(body[0], direction));
    if(addSegment){
        // Keep the old tail only for this tick to add exactly one segment.
        addSegment = false;
    }else{
        // Normal movement drops the tail after the head advances.
        body.pop_back();
    }       
}

// Reset all movement state rather than leaving queued turns from a previous round.
void Snake::Reset(){
    body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    direction = {1,0};
    dirQueue = std::queue<Vector2>();
}

// Queue at most two valid turns while rejecting immediate reversals.
void Snake::QueueDirection(Vector2 newDir){
    if(dirQueue.size() >= 2){
        return ;
        }
    // Compare against the last planned direction so reversing remains prohibited.
    Vector2 lastPlanned = dirQueue.empty()?direction:dirQueue.back();
    if(newDir.x + lastPlanned.x != 0 || newDir.y + lastPlanned.y != 0){
        dirQueue.push(newDir);
    }
}

// Fill the half of a segment that faces a neighboring body segment.
void Snake::DrawRoundedEnd(Vector2 dir, float px, float py) {
    float half = cellSize / 2.0f;
    if (dir.x == 1) {      
        DrawRectangleV({px+half, py}, {half, (float)cellSize}, blue);
    } else if (dir.x == -1) { 
        DrawRectangleV({px, py}, {half, (float)cellSize}, blue);
    } else if (dir.y == -1) { 
        DrawRectangleV({px, py}, {(float)cellSize, half}, blue);
    } else if (dir.y == 1) { 
        DrawRectangleV({px, py+half}, {(float)cellSize, half}, blue);
    }
}