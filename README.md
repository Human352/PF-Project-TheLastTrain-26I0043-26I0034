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

## Deterministic Check
The game uses no random numbers and no clock, so the same commands always give the same result.

To check it:
1. Build the game and run `./last_train`.
2. Play a full winning game. The commands were read from a text file, so both runs got exactly the same input.
3. When the game ends, copy `out/game_summary.txt` and call it `run1.txt`.
4. Run the game again with the same commands and copy the new summary as `run2.txt`.
5. Compare the two files:
```bash
diff run1.txt run2.txt
```
No output means the two summaries are identical.

Result of our test: both runs gave score 520, energy left 26 and time left 34, and the two files were identical.
The summary of this run is saved in `out/game_summary.txt`.

## Assumptions
- The game is won when all 14 tasks are complete. Quitting, running out of energy or running out of time ends it as a failed mission.
- The starting floor and room are chosen by the player. A start is accepted if the room has a way out to a neighbouring room. Floor 3 rooms 2, 3 and 4 are refused at the start.
- Stairs exist only in room 1. Floors 3 and 4 are not connected by stairs.
- Lift 1 serves floors 1 and 2 in rooms 2 and 3. Lift 2 is in room 4 on floors 2, 4 and 5 and needs the Lift Pass, or the Emergency Card when it is not yet working.
- The Energy Pack, Toolkit and Observation Token apply their bonus when collected and are not kept in the inventory.
- The Medical Kit is used in floor 4 room 1 to rescue the passenger.
- The Train Key objective is set when the cabinet is unlocked. The player then collects the item.
- Two commands were added beyond the required ones: `help` shows the commands and `load` loads `out/savegame.txt`.

## Work Split and Defects Handled

### Malaika Batool (26I-0043)
Files: `simulator.cpp`, `viewer_iface_core.cpp`, `logger.cpp`. She also fixed `validateStartingRoom` and `loadInitialState` in `level.cpp`.

### Manahil Mahmood (26I-0034)
Files: `util.cpp`, `physics.cpp`, `switches.cpp` and `level.cpp`.

### Defects found and how they were handled
| Defect | Where | How it was handled |
|---|---|---|
| A bad number in `initial-state.txt` (empty, letters, very long digits) crashed the game when converted | `loadInitialState` | Each number is checked first: not empty, only digits, at most 3 digits. A bad file now stops the game with an error message and exit code 1. Valid numbers are clamped to their limits. |
| Wrong variables and wrong starting values (inventory count, missing maximum score) | `loadInitialState` | Corrected the variables and set every default from the constants in `config.h`. |
| Starting room could be a room with no way out | `validateStartingRoom` | The rule was written down (assumption list). The room range is checked, and each step sideways is checked before the array is read. |
| Extra characters after the unlock code became a wrong command | `simulator.cpp` | The rest of the input line is skipped after the code is read. |
| A refused action changed the game state | all command handlers | Each handler decides first and changes the state last. A refused action changes nothing. |
| Unused parameter warnings in `canTraverse` | `physics.cpp` | The parameters are cast to void because the header cannot change. The build has no warnings. |
| The time limit value| `config.h`, `initial-state.txt` | Set to 100 as instructed, in all four places. |