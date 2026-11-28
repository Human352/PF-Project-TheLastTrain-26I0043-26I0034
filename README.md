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
- `data/`: Building map (`building.txt`), configuration (`initial-state.txt`) and `route.txt`, the list of commands for a full winning game used in the determinism check.
- `out/`: `savegame.txt` is written only when the `save` command is typed, and `game_summary.txt` is written at the end of every run. The committed `savegame.txt` is empty on purpose.
- `docs/`: Screenshots of the console UI, the project diagram and the flowchart.

## Commands

- move `<floor> <room>` (Moves to Target Floor and Target Room if possible)
- use `<symbol>` (Item from inventory to use if possible)
- collect `<symbol>` (Item from the current room to collect if possible)
- `help` (Shows all commands)
- unlock `<code>` (Unlocks the cabinet if valid code is given)
- inspect (Inspects the room for clue digits)
- save (Writes the current progress to `out/savegame.txt`. The file is only written when you type this command.)
- load (Reads the game back from `out/savegame.txt`. If there is no saved game, it prints "Not loaded." and the game continues.)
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

### Saving and resuming a game
Type `save` during a game to write the current progress to `out/savegame.txt`.
To resume later, start the program, enter any valid starting floor and room, then type `load`.
The game prints "Game loaded" and continues from the saved point: location, energy, time, score, inventory, room contents and finished tasks all come back.

## How to Win and Lose
- You win when all 14 tasks in the objectives checklist are done.
- The mission fails if you quit, or if energy or time reaches 0 before all tasks are done.
- In every case the final report is written to `out/game_summary.txt`.
- The maximum score is 520. Energy and time both start at 100.
- After the end title the game prints the final location, energy, time and score, for a win and for a loss.

## Deterministic Check
The game uses no random numbers and no clock, so the same commands always give the same result.

To check it:
1. Build the game and run `./last_train`.
2. Play a full winning game. The commands were read from a text file with input redirection (`./last_train < data/route.txt`), so both runs got exactly the same input.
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
- The project document does not name the command words, so we chose them. `help` was added to show the list of commands. `load` is needed because the document asks for loading a saved game.
- The +100 mission victory bonus is added when the game ends. The last dashboard therefore shows 420/520, and the final stats printed under the end title show 520/520.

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
| The time limit was not the required value | config.h, initial-state.txt | Set to 100 as instructed, in all four places. |

## Documentation

The images below are in the `docs/` folder.

### Console UI
The game screen in the middle of a run. It shows the dashboard, the building map with the player marker, the objectives checklist and the command list.

![Console UI during a run](docs/ConsoleUI.png)

### End screen
The screen after a winning run, with the final score, energy and time.

![End screen after a win](docs/ConsoleUI_End.png)

### Architecture diagram
Which module calls which, and which files each module reads or writes.

![Architecture diagram](docs/Project_Diagram.jpg)

### Flowchart
How one run goes, from loading the files to writing the summary report.

![Flowchart](docs/Flowchart.png)