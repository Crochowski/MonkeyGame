# Hungry Monkey

A C program that simulates a monkey catching falling treats.  
The game is played in a scrolling 2D grid where treats appear randomly and fall down each step.  
The monkey sits at the bottom row and can move left, right, or forward to maximize treats eaten.

## Project Structure

### Provided by University Lecturer
- `hungry_monkey.h` — constants, struct definitions, and the `move_monkey` function signature
- `hungry_monkey_printf.c` — main program loop, pseudo-random generator, field update, and screen printing

### Implemented by myself
- `move_monkey.c` — the monkey’s AI (tracks state, computes optimal path, decides moves)
- `CMakeLists.txt` — CMake build file

## How it works
- The field is a **30×20 grid** (`FIELD_HEIGHT × FIELD_WIDTH`).
- Treats randomly spawn at the top row with probability `P_NEW_TREAT` (5%).
- Each step, the field scrolls down and the monkey may move left, right, or stay.
- The monkey AI uses dynamic programming to build an optimal path to maximize treats.
- The simulation runs for ~100 steps and prints the field state after each move.

## Requirements
- C compiler supporting C11 (e.g. GCC, Clang, MSVC)
- [CMake](https://cmake.org/) ≥ 3.20

## How to Build

```bash
# From project root
cmake -S . -B build
cmake --build build
```

This creates an executable named hungry_monkey_printf.
You’ll see:

- The field printed to the terminal (1 = treat, 2 = monkey).

- Step-by-step updates, monkey moves, and cumulative treats eaten.

- Final score printed at the end.

Press Enter between steps to advance the simulation.

## Notes
- The pseudo-random numbers are pre-generated for deterministic runs.

- move_monkey.c maintains monkey state across turns, computes treat paths, and outputs the next move.