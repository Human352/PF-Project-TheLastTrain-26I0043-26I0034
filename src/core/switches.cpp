#include "switches.h"
#include "util.h"

bool canUseLift1(int fromFloor, int toFloor)
{
  if ( fromFloor == toFloor )
  {
    return 0;
  }     
  
  if ((fromFloor == 1 && toFloor == 2 ) || (fromFloor == 2 && toFloor == 1) )
  {
     return 1;
  }

  return 0;
}


bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
  if ( fromFloor == toFloor )
  {
    return 0;
  } 
  if( fromFloor != 1 && fromFloor != 3 && fromFloor != 4 )
  {
     return 0;
  }
  if( toFloor != 1 && toFloor != 3 && toFloor != 4 )
  {
    return 0;
  }
  if ( lift2Operational == 1 )
  {
    return 1;
  }
  if ( emergencyTripsLeft > 0 )
  {
     return 1;
  }
  return 0;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{

}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score)
{

}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if(objectives[OBJ_CLUE_4] == false || objectives[OBJ_CLUE_2] == false || objectives[OBJ_CLUE_7] == false)
    {
        return 0;
    }
    if(stringEquals(enteredCode,"427"))
    {
        return 1;
    }
    return 0;
}