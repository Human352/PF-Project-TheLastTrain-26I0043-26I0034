#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "state.h"
#include <iostream>
using namespace std;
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
                            int a = -1; // the i value of slot of item
                            for (int i = 0; i < entityCount; i++)
                            {
                              if (roomEntities[currentFloor-1][currentRoom-1][i] == itemSymbol)
                              {
                                a = i;
                                break;
                              }
                            }
                            if (a == -1)
                            {
                              return 0;
                            }
                            if (inventoryCount >= MAX_INVENTORY_CAPACITY)
                            {
                               return 0;
                            }
                             inventory[inventoryCount] = itemSymbol;
                                inventoryCount++;
                                applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
                                entityCount--;
                                for (int i = a; i < entityCount; i++)
                                {
                                  roomEntities[currentFloor-1][currentRoom-1][i] = roomEntities[currentFloor-1][currentRoom-1][i+1];
                                }
                                //master key
                                if (itemSymbol == ENT_MASTER_KEY)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                // energy pack
                                if (itemSymbol == ENT_ENERGY_PACK)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CLUE_4)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_FUSE)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CAT)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CONTROL_PANEL)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_LIFT_PASS)
                                {
                                  applyScoreDelta(score, SCORE_LIFT_PASS);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_MEDICAL_KIT)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CLUE_2)
                                {
                                  applyScoreDelta(score, SCORE_CLUE_FOUND);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CLUE_7)
                                {
                                  applyScoreDelta(score, SCORE_CLUE_FOUND);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CABINET_TRAIN_KEY)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_CAT_CARRIER)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                if (itemSymbol == ENT_OBSERVATION_TOKEN)
                                {
                                  applyScoreDelta(score, SCORE_KEY_COLLECT);
                                  objectives[OBJ_MASTER_KEY] = 1;
                                }
                                return 1;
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