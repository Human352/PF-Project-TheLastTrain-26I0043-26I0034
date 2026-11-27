#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "state.h"
#include "level.h" // we included for validate strt room
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const char *m = "move"; // move command
const char *q = "quit"; // quit command
const char *i = "inspect"; // inspect command
const char *c = "collect"; // collect command
const char *u = "use"; // use command
const char *ul = "unlock"; // unlock command
const char *s = "save"; // save command to file
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
  const char items[10] = {ENT_MASTER_KEY, ENT_ENERGY_PACK, ENT_EMERGENCY_TOOLKIT, ENT_FUSE, ENT_LIFT_PASS, ENT_MEDICAL_KIT, ENT_EMERGENCY_CARD, ENT_CABINET_TRAIN_KEY, ENT_CAT_CARRIER, ENT_OBSERVATION_TOKEN};
  
  bool st = validateStartingRoom(playerFloor, playerRoom, horizontalConn);
  while (playerFloor == 0 || playerRoom == 0 || !st)
  {
    cout << "Player Floor: ";
    if (!(cin >> playerFloor))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    }
    cout << "Player Room: ";
    if (!(cin >> playerRoom))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    }
    st = validateStartingRoom(playerFloor, playerRoom, horizontalConn);
  }
  renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  renderAsciiBuilding(playerFloor, playerRoom);
  renderRoomDetails(playerFloor, playerRoom,roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
  renderObjectivesChecklist(objectives); 
  char cmd[10];
  char *comd = cmd;
  bool end = 0;
  const char *msg = " ";
  do {
  cout << "Command: ";
  if (!(cin >> setw(10) >> comd))
  {
    if (cin.eof())
    {
      break;
    }
    else
    {
      cin.clear();
      continue;
    }
  }
  if (stringEquals(m, comd))
  { 
    int tr, tf; // target room target floor
    cout << "Target Floor-Target Room: ";
    if (!(cin >> tf >> tr))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    }
    bool move = handleMoveCommand(tf, tr,playerFloor, playerRoom, energy, time,horizontalConn, inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
    if (!move)
    {
      cout << "You can not go there." << endl;
      continue;
    }
    else 
    {
      msg = "You Moved";
    }
  }
  else if (stringEquals(i, comd))
  {
    bool inspect = handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1], objectives, score);
    if (!inspect)
    {
      cout << "You cannot inspect." << endl;
      continue;
    }
    else
    {
      msg = "You inspected";
    }
  }
  else if (stringEquals(c, comd))
  {
    char item;
    for (int i = 0; i < 10; i++)
    {
      cout << "(" << items[i] << "," << getEntityName(items[i]) <<  ") ";
    }
    cout << endl;
    if (!(cin >> item))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    
    }
    bool collect = handleCollectCommand(item, playerFloor, playerRoom, energy, time, score,roomEntities, entityCounts[playerFloor-1][playerRoom-1],inventory, inventoryCount, objectives);
    if (!collect)
    {
      cout << "You can not collect." << endl;
      continue;
    }
    else
    {
      msg = "You collected";
    }
  }
  else if (stringEquals(u, comd))
  {
    char item;
    for (int i = 0; i < inventoryCount; i++)
    {
      cout << inventory[i] << " ";
    }
    cout << endl;
    if (!(cin >> item))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    }
    bool use = handleUseCommand(item, playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives);
    if (!use)
    {
      cout << "You cannot use." << endl;
      continue;
    }
    else
    {
      msg = "You used";
    }
  }
  else if (stringEquals(ul, comd))
  {
    char code[5];
    if (!(cin >> setw(5) >> code))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        continue;
      }
    }
    bool unlock = handleUnlockCabinetCommand(code, playerFloor, playerRoom,objectives, score, roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
    if (!unlock)
    {
      cout << "You can not unlock." << endl;
      continue;
    }
    else
    {
      msg = "You unlocked";
    }
  }
  else if (stringEquals(q, comd))
  {
    break;
  }
  else if (stringEquals(s, comd))
  {
    bool state = saveGameStateToFile("./out/save.txt", playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
    if (!state)
    {
      cout << "Not saved." << endl;
      continue;
    }
    else
    {
      msg = "Game saved";
    }
  }
  else
  {
    cout << "Invalid Command" << endl;
    continue;
  }
  end = checkEndConditions(energy, time, objectives);
  clearScreen();
  cout << msg << endl;
  renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  renderAsciiBuilding(playerFloor, playerRoom);
  renderRoomDetails(playerFloor, playerRoom,roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
  renderObjectivesChecklist(objectives); 
  }
  while (!end);
  bool tasks = 1; // all done
  for (int i = 0; i < NUM_OBJECTIVES-2; i++)
  {
    if (objectives[i] == 0)
    {
      tasks = 0;
      break;
    }
  }
  if (tasks)
  {
    objectives[OBJ_MISSION_WON] = 1;
  }
  else
  {
    objectives[OBJ_MISSION_FAILED] = 1;
  }
  writeGameSummaryReport("./out/summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);
  

}
bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
                      {
                        if (targetFloor < 1 || targetFloor > NUM_FLOORS)
                        {
                          return 0;
                        }
                        if (targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
                        {
                          return 0;
                        }
                        if (targetRoom == currentRoom && targetFloor == currentFloor)
                        {
                          return 0;
                        }
                        int ecost = 0; // energy cost
                        int tcost = 0; // time cost
                        bool trips = 0;
                        char contype = CONN_NONE;
                        if (targetFloor == currentFloor)
                        {
                          bool c = isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, contype);
                          if (c == 0)
                          {
                            return 0;
                          }
                          bool d = canTraverse(targetFloor, targetRoom, contype, inventory, inventoryCount, emergencyTripsLeft, lift2Operational);
                          if (d == 0)
                          {
                            return 0;
                          }
                          if (contype == CONN_DOOR || contype == CONN_LOCKED_DOOR)
                          {
                            ecost = COST_MOVE_ORDINARY_ENERGY;
                            tcost = COST_MOVE_ORDINARY_TIME;
                          }
                          if (contype == CONN_WINDOW)
                          {
                            ecost = COST_MOVE_WINDOW_ENERGY;
                            tcost = COST_MOVE_WINDOW_TIME;
                          }
                        }
                        else
                        {
                          if (currentRoom == targetRoom && targetRoom == 1)
                         
                          {
                              if ((currentFloor == targetFloor+1) || (currentFloor+1 == targetFloor))
                              {
                                if ((currentFloor == 3 && targetFloor == 4) || (currentFloor == 4 && targetFloor == 3))
                                {
                                  return 0;
                                }
                                else 
                                {
                                  ecost = COST_MOVE_ORDINARY_ENERGY;
                                  tcost = COST_MOVE_ORDINARY_TIME;
                                }
                              }
                              else
                              {
                                return 0;
                              }
                          }
                          else 
                          {
                            bool x = canUseLift1(currentFloor, targetFloor);
                            bool y = canUseLift2(currentFloor, targetFloor, lift2Operational,emergencyTripsLeft);
                            if (!x && !y)
                            {
                            return 0;
                            }
                            else
                            { 
                              if (((currentRoom == 2 && targetRoom == 2) || (currentRoom == 3 && targetRoom == 3)) && x)
                              {
                                tcost = COST_MOVE_LIFT_TIME;
                                ecost = COST_MOVE_LIFT_ENERGY;
                              }
                              else if ((currentRoom == 4 && targetRoom == 4) && y )
                              {
                                if (lift2Operational == 0)
                                {
                                  int emg = hasItem(inventory,  inventoryCount, ENT_EMERGENCY_CARD);
                                  if (emg == 0)
                                  {
                                    return 0;
                                  }
                                  trips = 1;
                                }
                                else
                                {
                                  bool item = hasItem(inventory,  inventoryCount, ENT_LIFT_PASS);
                                  if (!item)
                                  {
                                    return 0;
                                  }
                                }
                                tcost = COST_MOVE_LIFT_TIME;
                                ecost = COST_MOVE_LIFT_ENERGY;
                              }
                              else
                              {
                                return 0;
                              }
                            }
                          }
                        }
                        if (trips)
                        {
                          emergencyTripsLeft--;
                        }
                        applyResourceDelta(energy, time, ecost, tcost);
                        currentRoom = targetRoom;
                        currentFloor = targetFloor;
                        return 1;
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
                            if (itemSymbol != ENT_MASTER_KEY &&  itemSymbol != ENT_FUSE && itemSymbol != ENT_LIFT_PASS && itemSymbol != ENT_CAT_CARRIER && itemSymbol != ENT_MEDICAL_KIT && itemSymbol != ENT_EMERGENCY_CARD && itemSymbol != ENT_CABINET_TRAIN_KEY && itemSymbol != ENT_ENERGY_PACK && itemSymbol != ENT_EMERGENCY_TOOLKIT && itemSymbol != ENT_OBSERVATION_TOKEN)
                            {
                              return 0;
                            }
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
                            if (itemSymbol != ENT_ENERGY_PACK && itemSymbol != ENT_EMERGENCY_TOOLKIT && itemSymbol != ENT_OBSERVATION_TOKEN)
                            {

                              if (itemSymbol == ENT_CABINET_TRAIN_KEY)
                            {
                              if (objectives[OBJ_TRAIN_KEY] == 0)
                              {
                                return 0;
                              }
                              
                            }
                              bool x = addItem(inventory, inventoryCount,itemSymbol); 
                              if (x == 0)
                              {
                                return 0;
                              }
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
                              
                            }
                            // lift pass            
                            else if (itemSymbol == ENT_LIFT_PASS)
                            {
                              applyScoreDelta(score, SCORE_LIFT_PASS);                        objectives[OBJ_LIFT_PASS] = 1;
                              
                            }
                            // cat carrier
                            else if (itemSymbol == ENT_CAT_CARRIER)
                            {
                             objectives[OBJ_CAT_CARRIER] = 1;
                             
                            }
                            // observation token
                            else if (itemSymbol == ENT_OBSERVATION_TOKEN)
                            {
                             applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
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
                          return 1;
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
                          return 1;
                      }
                      else if (currentFloor == 3 && currentRoom == 4 && itemSymbol == ENT_FUSE)
                      {
                          int a = hasItem(inventory,inventoryCount,itemSymbol);
                          if (a == 0)
                          {
                            return 0;
                          }
                          bool y = installFuseControlPanel(inventory, inventoryCount,objectives, score);
                          if (!y)
                          {
                            return 0;
                          }
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          return 1;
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
                          return 1;
                      }
                      return 0;
                    }
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,bool objectives[NUM_OBJECTIVES], int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount)
                                {
                                  if (currentFloor != 5 || currentRoom != 1)
                                  {
                                    return 0;
                                  }
                                  if (objectives[OBJ_CABINET_UNLOCKED] == 1)
                                  {
                                    return 0;
                                  }
                                  bool sym = 0; 
                                  for (int i = 0; i < entityCount; i++)
                                  {
                                    if (roomEntities[currentFloor-1][currentRoom-1][i] == ENT_CABINET_TRAIN_KEY)
                                    {
                                      sym = 1;
                                    }
                                  }
                                  if (sym == 0)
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
    bool x = 1; // all done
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