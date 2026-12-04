# Retro Snake Game

A grid-based Snake game written in C++ with raylib. Control the snake, collect food, avoid collisions, and try to set a new high score.

| Gameplay screenshots |
|---|
| <img src="assets/gameplay.png" alt="Gameplay" width="260"> <img src="assets/gameover.png" alt="Game over" width="260"> <img src="assets/gamepaused.png" alt="Game paused" width="260"> |

## How the Game Works

The game window is divided into a 25 by 25 grid. Each grid cell is 30 pixels wide and high, with a 75-pixel offset around the play area.

The snake starts with three segments. The `main.cpp` loop runs at up to 60 frames per second, while the snake moves once every 200 milliseconds. This timer keeps movement speed independent of the rendering frame rate.

### Movement

- Use the arrow keys to change direction.
- The snake cannot immediately reverse into itself.
- The game queues at most two planned direction changes.
- Every movement adds a new head segment and removes the tail segment.

### Food and Growth

Food is placed at a random grid position that does not overlap the snake. When the snake's head reaches the food:

1. The score increases by one.
2. The snake keeps its tail for that update, adding one segment.
3. A new food position is generated.
4. The high score is updated and saved if the current score exceeds it.

### Collisions

The round ends if the snake:

- Crosses the left, right, top, or bottom edge of the grid.
- Moves into its own body.

When the game ends, a game-over dialog displays the final score and high score. Press `Space` to reset the snake, score, and food position for a new round.

### Pause

Press `P` to pause or resume the game. While paused, the snake stops moving and a pause dialog is displayed over the game board.

## Controls

| Key | Action |
|---|---|
| Arrow Up | Move up |
| Arrow Down | Move down |
| Arrow Left | Move left |
| Arrow Right | Move right |
| `P` | Pause or resume |
| `Space` | Restart after game over |
| Window close button | Exit the game |

## Source Structure

| File | Responsibility |
|---|---|
| `src/main.cpp` | Opens the raylib window, handles input, runs the main loop, and draws the interface |
| `src/game.cpp/.hpp` | Coordinates movement, food, collisions, dialogs, score, pause, and high-score state |
| `src/snake.cpp/.hpp` | Stores the snake body, queues direction changes, moves, grows, resets, and draws the snake |
| `src/food.cpp/.hpp` | Chooses valid food positions and draws the food |
| `src/helper.cpp/.hpp` | Provides grid constants, colors, collision checks, and movement timing |

## Building and Running

This project is configured for raylib and C++ on Windows.

### Prerequisites

- A C++14-compatible compiler.
- raylib installed in a location visible to the project.
- `w64devkit`, expected at `C:/raylib/w64devkit/bin` by default in the `Makefile`.

### Build and Run

- Open `main.code-workspace` in Visual Studio Code, then press `F5` to build and launch the game with debugging.
- Alternatively, open a terminal in the project root directory and run `mingw32-make` to compile `main.exe`.
- After either build workflow, run `main.exe` from the project root.

raylib is statically linked (`RAYLIB_LIBTYPE ?= STATIC` in the `Makefile`), so `main.exe` runs standalone without external DLL files. The high-score file is automatically generated in the working directory the first time the game is played.

## High Score

The game loads and saves the high score using `Highscore.txt`. This filename is handled consistently in both `std::ifstream` and `std::ofstream`, and it matches the existing source code and root save file.

## Future Improvements

- Add sound effects for collecting food, pausing, and game over.
- Add progressive speed scaling as the player's score increases.
- Add a start menu with difficulty or speed presets.

## Contributing

This project is open-source, and any suggestions, bug reports, or improvements are welcome. Feel free to open an issue to discuss an idea or submit a pull request.

## License

This project is licensed under the [MIT License](LICENSE).