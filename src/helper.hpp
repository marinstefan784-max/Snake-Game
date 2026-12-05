#ifndef HELPER_HPP_INCLUDED
#define HELPER_HPP_INCLUDED
#pragma once
#include <raylib.h>
#include <deque>
#include <queue>
#include <raymath.h>

// Palette used for the playfield, snake, dialogs, and text.
extern Color green;
extern Color darkGreen;
extern Color blue;
extern Color red;
extern Color white;

// Width and height of one square grid cell in pixels.
constexpr int cellSize = 30;

// Number of playable cells along each axis.
constexpr int cellCount = 25;

// Margin in pixels between the window edge and the playable grid.
constexpr int offset = 75;

// Raylib timestamp from the most recent successful timer trigger.
extern double lastUpdateTime;

// Checks whether a grid position exists anywhere in a snake body deque.
bool elementInDeck(Vector2 element, std::deque<Vector2> deque);

// Returns true once per interval and remembers the time of the trigger.
bool eventTriggered(double interval);


#endif // HELPER_HPP_INCLUDED
