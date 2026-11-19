#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{

}

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
                       {
                        return 0;
                       }
bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{
                      applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
                      for (int i = 0; i < entityCount; i++)
                      {
                        if (objectives[1] == 0 && roomEntities[currentFloor-1][currentRoom-1][i] == '4')
                        {
                          applyScoreDelta(score, SCORE_CLUE_FOUND);
                          objectives[1] = 1;
                        }
                        if (objectives[2] == 0 && roomEntities[currentFloor-1][currentRoom-1][i] == '2')
                        {
                          applyScoreDelta(score, SCORE_CLUE_FOUND);
                          objectives[2] = 1;
                        }
                        if (objectives[3] == 0 && roomEntities[currentFloor-1][currentRoom-1][i] == '7')
                        {
                          applyScoreDelta(score, SCORE_CLUE_FOUND);
                          objectives[3] = 1;
                        }
                     }   
                     return 1;    
}
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
                          {
                            return 0;
                          }

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
                      {
                        return 0;
                      }
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
                                {
                                    return 0;
                                }

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    bool x = 1;
    for (int i = 0; i < NUM_OBJECTIVES-2; i++)
    {
      if (objectives[i] == 0)
      {
        x = 0;
        break;
      }
    }
    if (energy == 0 || time == 0 || x == 1)
    {
      return 1;
    }
    return 0;
}