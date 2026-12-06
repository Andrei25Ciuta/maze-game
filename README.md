# Terminal Maze Game

A terminal-based maze game written in C for Windows, featuring
random maze generation, shortest-path hints and progressive difficulty.

## Project Status

This project is currently under active development.
New features, improvements and optimizations will be added over time.

## Gameplay

![Maze Game Screenshot](screenshots/gameplay.png)

## Features

- Random maze generation using DFS
- Shortest-path hints using BFS
- Progressive maze size and difficulty
- Real-time timer
- Step counter
- Colored terminal interface
- Collision detection
- Unlimited levels
- Restart functionality

## Controls

| Key | Action |
|---|---|
| W / Up Arrow | Move up |
| S / Down Arrow | Move down |
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| H | Toggle hints |
| R | Restart level with a new maze |
| Q | Quit |

## Compilation and execution

Requires Windows and a C compiler such as GCC (MinGW).

Compile:

```bash
gcc maze-game.c -o maze-game.exe
```

Run:

```bash
./maze-game.exe
```

## Algorithms

### Depth-First Search (DFS)

Generates a random perfect maze using an iterative
stack-based backtracking algorithm.

### Breadth-First Search (BFS)

Finds the shortest path from the player's current
position to the exit using a queue.

## Technologies

- C programming language
- Windows Console API
- Graph algorithms
- Stacks and queues
- Two-dimensional arrays

## Future improvements

- Linux compatibility
- High score system
- Main menu
- Rendering optimization

## Author

Andrei Ciuta
