#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
// State Persistence using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                         {
                            ofstream file(filename);
                            if (!file)
                            {
                               cout << "The file does not exists." << endl;
                               return 0;
                            }
                            file << playerFloor << endl;
                            file << playerRoom << endl;
                            file << energy << endl;
                            file << time << endl;
                            file << score << endl;
                            file << inventoryCount << endl;
                            for (int i = 0; i < inventoryCount; i++)
                            {
                              file << inventory[i] << endl;
                            }
                            for (int i = 0; i < NUM_OBJECTIVES; i++)
                            {
                              file << objectives[i] << endl;
                            }
                            file << emergencyTripsLeft << endl;
                            for (int i = 0; i < NUM_FLOORS; i++)
                            {
                                 for (int j = 0; j < ROOMS_PER_FLOOR; j++)
                                 {
                                    file << entityCounts[i][j] << endl;
                                 }
                            }
                            for (int i = 0; i < 5; i++)
                            {
                              for (int j = 0; j < 4; j++)
                              {
                                 for (int k = 0; k < entityCounts[i][j]; k++)
                                 {
                                    file << roomEntities[i][j][k] << endl;
                                 }
                              }
                            }
                            
                            return 1;
                        }

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                           {
                            return 0;
                           }

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
                            {
                              ofstream summary(filename);
                              if (!summary)
                              {
                                 cout << "The file does not exists." << endl;
                                 return;
                              }
                              
                              summary << "Score: " << score << endl;
                              summary << "Remaining Energy: " << remainingEnergy << endl;
                              summary << "Remaining Time: " << remainingTime << endl;
                              summary << "Master key found: " << ((objectives[OBJ_MASTER_KEY])? "YES" : "NO") << endl;
                              summary << "Clue digit 4 found: " << ((objectives[OBJ_CLUE_4])? "YES" : "NO") << endl;
                              summary << "Clue digit 2 found: " << ((objectives[OBJ_CLUE_2])? "YES" : "NO") << endl;
                              summary << "Clue digit 7 found: " << ((objectives[OBJ_CLUE_7])? "YES" : "NO") << endl;
                              summary << "Cabinet unlocked: " << ((objectives[OBJ_CABINET_UNLOCKED])? "YES" : "NO") << endl;
                              summary << "Train key gained: " << ((objectives[OBJ_TRAIN_KEY])? "YES" : "NO") << endl;
                              summary << "Fuse collected: " << ((objectives[OBJ_FUSE_COLLECTED])? "YES" : "NO") << endl;
                              summary << "Fuse installed: " << ((objectives[OBJ_FUSE_INSTALLED])? "YES" : "NO") << endl;
                              summary << "Lift pass collected: " << ((objectives[OBJ_LIFT_PASS])? "YES" : "NO") << endl;
                              summary << "Lift 2 active: " << ((objectives[OBJ_LIFT2_ACTIVE])? "YES" : "NO") << endl;
                              summary << "Passenger rescued: " << ((objectives[OBJ_PASSENGER_RESCUED])? "YES" : "NO") << endl;
                              summary << "Cat carrier collected: " << ((objectives[OBJ_CAT_CARRIER])? "YES" : "NO") << endl;
                              summary << "Cat secured: " << ((objectives[OBJ_CAT_SECURED])? "YES" : "NO") << endl;
                              summary << "Train prepared: " << ((objectives[OBJ_TRAIN_PREPARED])? "YES" : "NO") << endl;
                              summary << "Mission won: " << ((objectives[OBJ_MISSION_WON])? "YES" : "NO") << endl;
                              summary << "Mission failed: " << ((objectives[OBJ_MISSION_FAILED])? "YES" : "NO") << endl;
                              if (victory)
                              {
                                 summary << "The player won." << endl;
                              }
                              else
                              {
                                 summary << "The player lost." << endl;
                              }
                              summary.close();
                           }