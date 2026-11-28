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
#include <limits>
using namespace std;
const char *move_c = "move"; // move command
const char *quit_c = "quit"; // quit command
const char *inspect_c = "inspect"; // inspect command
const char *collect_c = "collect"; // collect command
const char *use_c = "use"; // use command
const char *unlock_c = "unlock"; // unlock command
const char *save_c = "save"; // save command to file
const char *load_c = "load"; //load the game from the savegame.txt
const char *help_c = "help"; // cmd to show all comands
void runSimulation(int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
  const char items[10] = {ENT_MASTER_KEY, ENT_ENERGY_PACK, ENT_EMERGENCY_TOOLKIT, ENT_FUSE, ENT_LIFT_PASS, ENT_MEDICAL_KIT, ENT_EMERGENCY_CARD, ENT_CABINET_TRAIN_KEY, ENT_CAT_CARRIER, ENT_OBSERVATION_TOKEN};
  
  bool valid = validateStartingRoom(playerFloor, playerRoom, horizontalConn);
  while (playerFloor == 0 || playerRoom == 0 || !valid)
  {
    // player room and floor
    cout << "Player Floor: ";
    if (!(cin >> playerFloor))
    {
      if (cin.eof())
      {
        return;
      }
      else
      {
        cin.clear();
        cin.ignore(100,'\n');
        continue;
      }
    }
    cout << "Player Room: ";
    if (!(cin >> playerRoom))
    {
      if (cin.eof())
      {
        return;
      }
      else
      {
        cin.clear();
        cin.ignore(100,'\n');
        continue;
      }
    }
    valid = validateStartingRoom(playerFloor, playerRoom, horizontalConn);
  }
  renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  renderAsciiBuilding(playerFloor, playerRoom);
  renderRoomDetails(playerFloor, playerRoom,roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
  renderObjectivesChecklist(objectives); 
  // taking comands
  char cmd[20];
  bool end = 0;
  const char *msg = " ";
  do {
  cout << "Command: ";
  if (!(cin >> setw(20) >> cmd))
  {
    if (cin.eof())
    {
      break;
    }
    else
    {
      cin.clear();
      cin.ignore(100,'\n');
      continue;
    }
  }
  if (stringEquals(help_c, cmd))
  {
    cout << move_c << " " << quit_c << " "<< inspect_c << " " << collect_c << " " << use_c << " " << unlock_c << " " << save_c << " " << load_c << " " << help_c << endl;
    continue;
  }
  else if (stringEquals(move_c, cmd))
  { 
    int tr, tf; // target room target floor
    if (!(cin >> tf >> tr))
    {
      if (cin.eof())
      {
        break;
      }
      else
      {
        cin.clear();
        cin.ignore(100,'\n');
        continue;
      }
    }
    bool move = handleMoveCommand(tf, tr,playerFloor, playerRoom, energy, time,horizontalConn, inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
    if (!move)
    {
      cout << "You can not go there. Check the connection, the lift or the key." << endl;
      continue;
    }
    else 
    {
      msg = "You Moved";
    }
  }
  else if (stringEquals(inspect_c, cmd))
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
  else if (stringEquals(collect_c, cmd))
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
        cin.ignore(100,'\n');
        continue;
      }
    }
    cin.ignore(100,'\n');
    bool collect = handleCollectCommand(item, playerFloor, playerRoom, energy, time, score,roomEntities, entityCounts[playerFloor-1][playerRoom-1],inventory, inventoryCount, objectives);
    if (!collect)
    {
      cout << "Nothing like that to collect here, or the Train Key needs the cabinet unlocked first." << endl;
      continue;
    }
    else
    {
      msg = "You collected";
    }
  }
  else if (stringEquals(use_c, cmd))
  {
    char item;
    if (inventoryCount == 0)
    {
      cout << "Nothing in inventory." << endl;
      continue;
    }
    for (int i = 0; i < inventoryCount; i++)
    {
      cout << "(" << inventory[i] << "," << getEntityName(inventory[i]) <<  ") ";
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
        cin.ignore(100,'\n');
        continue;
      }
    }
    cin.ignore(100,'\n');
    bool use = handleUseCommand(item, playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives);
    if (!use)
    {
      cout << "You can not use that item here." << endl;
      continue;
    }
    else
    {
      msg = "You used";
    }
  }
  else if (stringEquals(unlock_c, cmd))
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
        cin.ignore(100,'\n');
        continue;
      }
    }
    cin.ignore(100,'\n');
    bool unlock = handleUnlockCabinetCommand(code, playerFloor, playerRoom,objectives, score, roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
    if (!unlock)
    {
      cout << "Wrong code, or you are not in the cabinet room." << endl;
      continue;
    }
    else
    {
      msg = "You unlocked";
    }
  }
  else if (stringEquals(quit_c, cmd))
  {
    break;
  }
  else if (stringEquals(save_c, cmd))
  {
    bool state = saveGameStateToFile("./out/savegame.txt", playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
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
  else if (stringEquals(load_c, cmd))
  {
    bool load = loadGameStateFromFile("./out/savegame.txt", playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
    if (!load)
    {
      cout << "Not loaded." << endl;
      continue;
    }
    else
    {
      msg = "Game loaded";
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
  cout << endl;
  if (tasks)
  {
    objectives[OBJ_MISSION_WON] = 1;
    applyScoreDelta(score, SCORE_MISSION_VICTORY);
    printHeader("MISSION COMPLETE");
    renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  }
  else
  {
    objectives[OBJ_MISSION_FAILED] = 1;
    printHeader("MISSION FAILED");
    renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  }
  writeGameSummaryReport("./out/game_summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);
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
                              if (((currentRoom == 2 || currentRoom == 3) && (targetRoom == 2 || targetRoom == 3)) && x)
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
bool handleInspectCommand(int currentFloor, int currentRoom,int& energy, int& time,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount,bool objectives[NUM_OBJECTIVES], int& score)
{
    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    for (int i = 0; i < entityCount; i++)
    {
        if (!objectives[OBJ_CLUE_4] && roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CLUE_4)
        {
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            objectives[OBJ_CLUE_4] = 1;
        }
        if (!objectives[OBJ_CLUE_2] && roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CLUE_2)
        {
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            objectives[OBJ_CLUE_2] = 1;
        }
        if (!objectives[OBJ_CLUE_7] && roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CLUE_7)
        {
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            objectives[OBJ_CLUE_7] = 1;
        }
    }
    return 1;
}
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entityCount,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES])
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
    applyScoreDelta(score, SCORE_LIFT_PASS);                        
    objectives[OBJ_LIFT_PASS] = 1;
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