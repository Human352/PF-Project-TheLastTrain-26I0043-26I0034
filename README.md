# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Project Members

Malaika Batool (26I-0043) and Manahil Mahmood (26I-0034)

Section A (AI)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

## Commands

- move `<floor> <room>` (Moves to Target Floor and Target Room if possible)
- use `<symbol>` (Item from inventory to use if possible)
- collect `<symbol>` (Item from the current room to collect if possible)
- help (Shows all commands)
- unlock `<code>` (Unlocks the cabinet if valid code is given)
- inspect (Inspects the room for clue digits)
- save (Saves the progress in savegame.txt)
- load (Loads the game from savegame.txt)
- quit (Quits the game)

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```
## How to Run
```bash
./last_train
```
The game first asks for the starting floor and room. After that it asks for one command at a time. Type `help` to see all commands.

## How to Win and Lose
- You win when all 14 tasks in the objectives checklist are done.
- The mission fails if you quit, or if energy or time reaches 0 before all tasks are done.
- In every case the final report is written to `out/game_summary.txt`.
- The maximum score is 520. Energy and time both start at 100.


