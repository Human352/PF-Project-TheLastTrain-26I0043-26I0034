#include "level.h"
#include "util.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
// Building & Level Parsing using primitive parallel arrays
bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (filename == NULL || filename[0] == '\0')
    {
        return 0;
    }

    ifstream file(filename);
    if (!file)
    {
        return 0;
    }
    // set everything to null
    for (int i = 0; i < NUM_FLOORS; i++)
    {
        for (int j = 0; j < ROOMS_PER_FLOOR; j++)
        {
            entityCounts[i][j] = 0;
            if (j < ROOMS_PER_FLOOR - 1)
            {
                horizontalConn[i][j] = CONN_NONE;
            }
            for (int re = 0; re < MAX_ENTITIES_PER_ROOM; re++)
            {
                roomEntities[i][j][re] = ENT_NONE;
            }
        }
    }
    string line;
    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        if (line.find("D = ") == 0)
        {
            break;
        }

        int floorIdx = -1;
        int fn = 0; // floor numbr
        int len = static_cast<int>(line.length());

        if (line.find("-R1") != string::npos)
        {
            // floor no. and idx
            for (int i = 0; i <= len - 3; i++)
            {
                if (line[i] == 'F' && line[i + 2] == '-')
                {
                    fn = line[i + 1] - '0';
                    floorIdx = fn - 1;
                    break;
                }
            }

            if (floorIdx < 0 || floorIdx >= NUM_FLOORS)
            {
                file.close();
                return 0;
            }

            int connIndex = 0; // indexes of connections on each floor
            for (int j = 0; j < len; j++)
            {
                char ch = line[j];
                
                if (ch == 'D' || ch == 'W' || ch == 'L' || ch == '#')
                {
                    if (ch != 'L' && (j + 1) < len && line[j + 1] != '1' && connIndex < ROOMS_PER_FLOOR - 1)
                    {
                        horizontalConn[floorIdx][connIndex] = ch;
                        connIndex++;
                    }
                    if (ch == 'L' && (j + 1) < len && (line[j + 1] == '1' || line[j + 1] == '2') && connIndex < ROOMS_PER_FLOOR - 1)
                    {
                        connIndex++;
                    }
                    if (ch == 'L' && (j + 1) < len && (line[j + 1] != '1' && line[j + 1] != '2') && connIndex < ROOMS_PER_FLOOR - 1)
                    {
                        horizontalConn[floorIdx][connIndex] = ch;
                        connIndex++;
                    }
                
                }
                
            }
            if (!(getline(file,line)))
            {
                file.close();
                return 0;
            }
            len = static_cast<int>(line.length());
            int roomIdx = -1;
            
            for (int a = 0; a < len; a++)
            {
                roomIdx = (a - 9)/12;
                if (roomIdx >= ROOMS_PER_FLOOR || a < 9)
                {
                    continue;
                }
                
                char c = line[a];
                if (!(c == ENT_MASTER_KEY || c == ENT_ENERGY_PACK || c == ENT_EMERGENCY_TOOLKIT || c == ENT_CLUE_4 || c == ENT_FUSE ||  c == ENT_CAT || c == ENT_CONTROL_PANEL || c == ENT_LIFT_PASS || c == ENT_PASSENGER || c == ENT_MEDICAL_KIT || c == ENT_EMERGENCY_CARD || c == ENT_CLUE_2 || c == ENT_CLUE_7 || c == ENT_CABINET_TRAIN_KEY || c == ENT_CAT_CARRIER || c == ENT_OBSERVATION_TOKEN))
                {
                    continue;
                }
                if (entityCounts[floorIdx][roomIdx] >= MAX_ENTITIES_PER_ROOM)
                {
                    continue;
                }
                roomEntities[floorIdx][roomIdx][entityCounts[floorIdx][roomIdx]] = c;
                entityCounts[floorIdx][roomIdx]++;
            }
        }
    }
    file.close();
    return 1;
}
bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
                      {

                      }
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
  if( startFloor < 1 || startFloor > NUM_FLOORS )
  {
    return 0;
  }
  if( startRoom < 1 || startRoom > ROOMS_PER_FLOOR )
  {
    return 0;
  } 
  int floorIdx = startFloor - 1; //
  int roomIdx = startRoom - 1; //
  bool hasOpenConn = 0; //
  char leftConn; //
  char rightConn; //
  if( roomIdx > 0 ) 
  {
    leftConn = horizontalConn[floorIdx][roomIdx - 1];
    if ( leftConn != CONN_NONE && leftConn != CONN_SOLID_WALL )
    {
      hasOpenConn = 1;
    }
    
  }
  if( roomIdx < ROOMS_PER_FLOOR - 1)
  {
    rightConn = horizontalConn[floorIdx][roomIdx];
    if ( rightConn != CONN_NONE && rightConn != CONN_SOLID_WALL )
    {
      hasOpenConn = 1;
    }
  }
  if (hasOpenConn == 0)
  {
    return 0;
  }
  return 1;
}

const char* getEntityName(char entitySymbol)
{
 if (entitySymbol=='<'){
        return "Master Key";
    }
    else if(entitySymbol==')'){
        return "Energy Pack";
    }
    else if (entitySymbol=='%'){
        return "Medical Kit";
    }
    else if (entitySymbol=='@'){
        return "Cat Carrier";
    }
    else if (entitySymbol=='^'){
        return "Train/Cabinet Key";
    }
    else if (entitySymbol=='*'){
        return "Fuse";
    }
    else if (entitySymbol=='('){
        return "Lift Pass";
    }
    else if (entitySymbol=='$'){
        return "Emergency Access Card";
    }
    else if (entitySymbol==';'){
        return "Control Panel";
    }
    else if (entitySymbol=='~'){
        return "Cat";
    }
    else if (entitySymbol=='&'){
        return "Observation Token";
    }
    else if (entitySymbol=='!'){
        return "Injured Passenger";
    }
    else if (entitySymbol=='4'){
        return "Clue Digit 4";
    }
    else if(entitySymbol=='2'){
        return "Clue Digit 2";
    }
    else if (entitySymbol=='7'){
        return "Clue Digit 7";
    }
    else if (entitySymbol=='\\'){
        return "Emergency Tool Kit";
    }
    else {
        return "Unknown Entity/item";
}
}
