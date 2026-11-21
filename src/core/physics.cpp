#include "physics.h"
#include "util.h"

/**
 *
 * @param fromF
 * @param fromR
 * @param toF
 * @param toR
 * @param horizontalConn
 * @param outConnType
 * @return
 */
bool isDirectlyConnected(
	int fromF,
	int fromR,
	int toF,
	int toR,
	const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
	char &outConnType
) {}

/**
 *
 * @param targetFloor
 * @param targetRoom
 * @param connType
 * @param inventory
 * @param inventoryCount
 * @param emergencyTripsLeft
 * @param lift2Operational
 * @return
 */
bool canTraverse(
	int targetFloor,
	int targetRoom,
	char connType,
	const char inventory[MAX_INVENTORY_CAPACITY],
	int inventoryCount,
	int emergencyTripsLeft,
	bool lift2Operational
) {}

/**
 *
 * @param energy
 * @param time
 * @param deltaEnergy
 * @param deltaTime
 */
void applyResourceDelta(int &energy, int &time, int deltaEnergy, int deltaTime) {
	energy += deltaEnergy;
	time += deltaTime;
	if(energy < 0) energy = 0;
	if(time < 0) time = 0;
	energy = clampInt(energy, 0, MAX_ENERGY);
	time = clampInt(time, 0, MAX_TIME);
	return;
}

/**
 *
 * @param score
 * @param deltaScore
 */
void applyScoreDelta(int &score, int deltaScore) {
	score += deltaScore;
	if(score < 0) score = 0;
	return;
}

/**
 * \@param inventory
 * \@param inventoryCount
 * \@param itemSymbol
 * \@return
 * @param inventory
 * @param inventoryCount
 * @param itemSymbol
 * @return
 */
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) {
	if(inventoryCount > 0) for(int i = 0; i < inventoryCount; ++i) if(inventory[i] == itemSymbol) return 1;
	return 0;
}

/**
 *
 * @param inventory
 * @param inventoryCount
 * @param itemSymbol
 * @return
 */
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, char itemSymbol) {
	if(inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY) return 0;
	if(hasItem(inventory, inventoryCount, itemSymbol) == 1) return 0;
	inventory[inventoryCount] = itemSymbol;
	inventoryCount += 1;
	return 1;
}

/**
 *
 * @param inventory
 * @param inventoryCount
 * @param itemSymbol
 * @return
 */
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount, char itemSymbol) {
	if(inventoryCount <= 0) return 0;
	for(int i = 0; i < inventoryCount; ++i) if(inventory[i] == itemSymbol) {
		for(int j = i; j <= inventoryCount - 2; ++j) inventory[j] = inventory[j + 1];
		inventoryCount -= 1;
		return 1;
	}
	return 0;
}
