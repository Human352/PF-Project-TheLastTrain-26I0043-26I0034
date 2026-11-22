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
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            // energy pack
                            else if (itemSymbol == ENT_ENERGY_PACK)
                            {
                              applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
                            }
                            // emergency toolkit
                            else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
                            {
                              applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
                            }
                            // fuse collection
                            else if (itemSymbol == ENT_FUSE)
                            {
                              objectives[OBJ_FUSE_COLLECTED] = 1;
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            // lift pass            
                            else if (itemSymbol == ENT_LIFT_PASS)
                            {
                              applyScoreDelta(score, SCORE_LIFT_PASS);                        objectives[OBJ_LIFT_PASS] = 1;
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            // cat carrier
                            else if (itemSymbol == ENT_CAT_CARRIER)
                            {
                             objectives[OBJ_CAT_CARRIER] = 1;
                             bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            // observation token
                            else if (itemSymbol == ENT_OBSERVATION_TOKEN)
                            {
                             applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
                            }
                            // medical kit
                            else if (itemSymbol == ENT_MEDICAL_KIT)
                            {
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            // Emergency card
                            else if (itemSymbol == ENT_EMERGENCY_CARD)
                            {
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
                            }
                            return 1;
                          }

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
                      {
                        if (currentFloor == 4 && currentRoom == 1 && itemSymbol == ENT_MEDICAL_KIT)
                        {
                          int a = hasItem(inventory,inventoryCount,itemSymbol);
                          if (a == 0)
                          {
                            return 0;
                          }
                          if (objectives[OBJ_PASSENGER_RESCUED])
                          {
                            return 0;
                          }
                          objectives[OBJ_PASSENGER_RESCUED] = 1;
                          applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          removeItem(inventory,inventoryCount,itemSymbol);
                          
                      }
                      else if (currentFloor == 3 && currentRoom == 3 && itemSymbol == ENT_CAT_CARRIER)
                        {
                          int a = hasItem(inventory,inventoryCount,itemSymbol);
                          if (a == 0)
                          {
                            return 0;
                          }
                          if (objectives[OBJ_CAT_SECURED])
                          {
                            return 0;
                          }
                          objectives[OBJ_CAT_SECURED] = 1;
                          applyScoreDelta(score, SCORE_SECURE_CAT);
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          removeItem(inventory,inventoryCount,itemSymbol);
                      }
                      else if (currentFloor == 3 && currentRoom == 4 && itemSymbol == ENT_FUSE)
                        {
                          int a = hasItem(inventory,inventoryCount,itemSymbol);
                          if (a == 0)
                          {
                            return 0;
                          }
                          if (objectives[OBJ_FUSE_INSTALLED])
                          {
                            return 0;
                          }
                          objectives[OBJ_FUSE_INSTALLED	D] = 1;
                          applyScoreDelta(score, SCORE_INSTALL_FUSE);
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          removeItem(inventory,inventoryCount,itemSymbol);
                      }
                      else if (currentFloor == 5 && currentRoom == 2 && itemSymbol == ENT_CABINET_TRAIN_KEY)
                        {
                          int a = hasItem(inventory,inventoryCount,itemSymbol);
                          if (a == 0)
                          {
                            return 0;
                          }
                          if (objectives[OBJ_TRAIN_PREPARED])
                          {
                            return 0;
                          }
                          objectives[OBJ_TRAIN_PREPARED] = 1;
                          applyScoreDelta(score, SCORE_PREPARE_TRAIN);
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          removeItem(inventory,inventoryCount,itemSymbol);
                      }
                      return 1;
                    }
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
                                {
                                  if (currentFloor != 5 || currentRoom != 1)
                                  {
                                    return 0;
                                  }
                                  if (objectives[OBJ_CABINET_UNLOCKED] == 1)
                                  {
                                    return 0;
                                  } 
                                  bool cod = verifyCabinetCode(code, objectives);
                                  if (!cod)
                                  {
                                    return 0;
                                  }
                                  objectives[OBJ_CABINET_UNLOCKED] = 1;
                                  applyScoreDelta(score, SCORE_CABINET_UNLOCK);
                                  // train key in cabinet
                                  objectives[OBJ_TRAIN_KEY] = 1;
                                  applyScoreDelta(score, SCORE_TRAIN_KEY);
                                  return 1;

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