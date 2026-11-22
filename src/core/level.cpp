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
        return false;
    }

    ifstream file(filename);
    if (!file)
    {
        return false;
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
                roomEntities[i][j][re] = '\0';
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
                return false;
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
        }
    }
    file.clear(); // resting flags
    file.seekg(0); // strating the pointer from strt
    int c = 0; // count for num of lines
    while (getline(file, line))
    {
        if (line.find("D = ") == 0)
        {
            break;
        }
        c++;
    }
    
    file.close();
    return true;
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
