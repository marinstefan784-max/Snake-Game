#ifndef SNAKE_HPP_INCLUDED
#define SNAKE_HPP_INCLUDED

#pragma once
#include <raylib.h>
#include <deque>
#include "helper.hpp"

// Stores and draws the player-controlled snake, including queued movement and growth.
class Snake{
    public:
        // Ordered grid positions of the head and tail segments.
        std::deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};

        // Current movement direction as a grid-space vector.
        Vector2 direction = {1,0};

        // When true, the next update extends the body instead of moving it.
        bool addSegment = false;

        // Short buffer of direction changes to apply on later updates.
        std::queue<Vector2> dirQueue;

        // Draws every snake segment with direction-aware rounded ends and eyes.
        void Draw();

        // Moves the head one cell and removes or grows the tail.
        void Update();

        // Restores the snake to its initial length and direction.
        void Reset();
    private:
        // Safely queues a turn while preventing immediate reverse directions.
        void QueueDirection(Vector2 newDir);

        // Extends a segment toward the neighboring grid position.
        void DrawRoundedEnd(Vector2 dir, float px, float py);
};
#endif // SNAKE_HPP_INCLUDED
