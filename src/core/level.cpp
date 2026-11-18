#include "level.h"
#include "util.h"
#include <iostream>
using namespace std;
// Building & Level Parsing using primitive parallel arrays
bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                     {

                     }
bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
                      {

                      }
bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
                          {
                            return 0;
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
