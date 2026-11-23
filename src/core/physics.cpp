#include "physics.h"
#include "util.h"
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType)
{  
  outConnType = CONN_NONE;
  if ( fromF < 1 || fromF >  NUM_FLOORS || toF < 1 || toF > NUM_FLOORS )
  {
    return 0;
  }
  
  if ( fromR < 1 || fromR >  ROOMS_PER_FLOOR || toR < 1 || toR > ROOMS_PER_FLOOR )
  {
    return 0;
  } 
  int fromFIdx = fromF - 1;
  int toFIdx = toF - 1;
  int fromRIdx = fromR - 1;
  int toRIdx = toR - 1;
  if ( fromFIdx != toFIdx )
  {
    return 0;
  }
  int diff = fromRIdx - toRIdx;
  if (diff != 1 && diff != -1)
  {
     return 0;
  }
  int connCol = (toRIdx < fromRIdx)? toRIdx : fromRIdx;
  char conn = horizontalConn[fromFIdx][connCol];
  if (conn == CONN_NONE || conn == CONN_SOLID_WALL)
  {
    return 0;
  }
  outConnType = conn;
  return 1;
}
                         
bool canTraverse(
	int targetFloor,
	int targetRoom,
	char connType,
	const char inventory[MAX_INVENTORY_CAPACITY],
	int inventoryCount,
	int emergencyTripsLeft,
	bool lift2Operational
) 
{
  if (targetFloor < 1 || targetFloor > NUM_FLOORS)
  {
    return 0;
  }
  if (targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR)
  {
    return 0;
  }
  if (connType == CONN_NONE || connType == CONN_SOLID_WALL)
  {
    return 0;
  }
  if (connType == CONN_WINDOW || connType == CONN_DOOR)
  {
     return 1;
  }
  if (connType == CONN_LOCKED_DOOR)
  {
    for(int i = 0; i<= inventoryCount - 1; i++)
    {
      if (inventory[i] == ENT_MASTER_KEY)
      {
        return 1;
      }
    }
    return 0;
  }
  if (connType == '2')
  {
    if (lift2Operational == 1 || emergencyTripsLeft > 0)
    {
       return 1;
    }
    else 
    {
       return 0;
    }
    
  }
  return 1;
}


void applyResourceDelta(int &energy, int &time, int deltaEnergy, int deltaTime) 
{
	energy += deltaEnergy;
	time += deltaTime;
	energy = clampInt(energy, 0, MAX_ENERGY);
	time = clampInt(time, 0, MAX_TIME);
}


void applyScoreDelta(int &score, int deltaScore) 
{
	score += deltaScore;
	if(score < 0) 
  {
    score = 0;
  }
}



bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) 
{
	if(inventoryCount > 0) 
	{
		for(int i = 0; i < inventoryCount; ++i)
		{
			if(inventory[i] == itemSymbol) 
			{
				return 1;
			}
		}
	}		
	return 0;
}


bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, char itemSymbol) {
	if(inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY) return 0;
	if(hasItem(inventory, inventoryCount, itemSymbol) == 1) return 0;
	inventory[inventoryCount] = itemSymbol;
	inventoryCount += 1;
	return 1;
}


 
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, char itemSymbol) 
{
     if( inventoryCount <= 0)
  {
     return 0;
  }
  for( int i=0; i < inventoryCount; i++ )
  {
    if( inventory[i] == itemSymbol )
    {
      for( int j=i; j <= inventoryCount - 2; j++ )
      {
        inventory[j] = inventory[j+1];
      }
      inventoryCount-= 1;
      return 1;
    }
  }
  return 0;
}
