#include "switches.h"
#include "util.h"
#include "physics.h" // we included
#include "config.h" // we included
#include <iostream>
using namespace std;
//canUseLift1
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
// canUseLift2
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
  if ( fromFloor == toFloor )
  {
    return 0;
  } 
  if( fromFloor != 2 && fromFloor != 4 && fromFloor != 5 )
  {
     return 0;
  }
  if( toFloor != 2 && toFloor != 4 && toFloor != 5 )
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
//unlockFloor3Door
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
  for (int i=0; i <= inventoryCount - 1; i++)
  {
    if (inventory[i] == ENT_MASTER_KEY)
    {
      return 1;
    }
  }
  return 0;
}
//installFuseControlPanel
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& score)
{
  if (objectives[OBJ_FUSE_INSTALLED] == 1)
  {
    return 0;
  } 
  if (objectives[OBJ_LIFT2_ACTIVE] == 1)
  {
    return 0;
  } 
  int fuseIdx = -1;
  for (int i=0; i < inventoryCount; i++)
  {
    if (inventory[i] == ENT_FUSE)
    {
     fuseIdx = i;
     break;
    }
  }
  if (fuseIdx == -1)
  {
    return 0;
  }
  for (int j = fuseIdx; j+1 < inventoryCount; j++)
  {
    inventory[j] = inventory[j+1];
  }
  inventoryCount--;
  objectives[OBJ_FUSE_INSTALLED] = 1;
  objectives[OBJ_LIFT2_ACTIVE] = 1;
  applyScoreDelta(score, SCORE_INSTALL_FUSE);
  return 1;
}
//verifyCabinetCode
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if(objectives[OBJ_CLUE_4] == 0 || objectives[OBJ_CLUE_2] == 0 || objectives[OBJ_CLUE_7] == 0)
    {
        return 0;
    }
    if(stringEquals(enteredCode,"427"))
    {
        return 1;
    }
    return 0;
}