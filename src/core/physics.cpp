#include "physics.h"
#include "util.h"
bool isDirectlyConnected(
	int fromF,
	int fromR,
	int toF,
	int toR,
	const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
	char &outConnType
) 
{
  outConnType = CONN_NONE;
  if ( fromF < 0 || fromF >=  NUM_FLOORS || toF < 0 || toF >= NUM_FLOORS )
  {
    return 0;
  }
  
  if ( fromR < 0 || fromR >=  ROOMS_PER_FLOOR || toR < 0 || toR >= ROOMS_PER_FLOOR )
  {
    return 0;
  } 
  
  if ( fromF != toF )
  {
    return 0;
  }
  int diff = fromR - toR;
  if (diff != 1 && diff != -1)
  {
     return 0;
  }
  int connCol = fromR;
  if( toR < fromR )
  {
     connCol = toR;
  }
  char conn = horizontalConn[fromF][connCol];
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

}


void applyResourceDelta(int &energy, int &time, int deltaEnergy, int deltaTime) {
	energy += deltaEnergy;
	time += deltaTime;
	if(energy < 0) energy = 0;
	if(time < 0) time = 0;
	energy = clampInt(energy, 0, MAX_ENERGY);
	time = clampInt(time, 0, MAX_TIME);
	return;
}


void applyScoreDelta(int &score, int deltaScore) {
	score += deltaScore;
	if(score < 0) score = 0;
	return;
}



bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) {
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


 
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, char itemSymbol) {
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
