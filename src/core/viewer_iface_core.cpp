#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <iomanip>
#include "level.h" // for using getentity function
using namespace std;
// Terminal Visualization using primitive variables
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
                        cout << endl << "=" << setfill('=') << setw(20) << "=" << setfill(' ')<< endl;
                        cout << "Location:\t" << "Floor " << playerFloor << " Room " << playerRoom << endl;
                        cout << "Energy: " << energy << "/" << MAX_ENERGY << endl;
                        cout << "Time: " << time << "/" << MAX_TIME << endl;
                        cout << "Score: " << score << "/520" << endl;
                        cout << "Inventory: ";
                        if (inventoryCount != 0)
                        {
                            for (int i = 0; i < inventoryCount; i++)
                            {
                                cout << getEntityName(inventory[i]) << " ";
                            }
                            cout << endl;
                        }
                        else 
                        {
                            cout << "Empty" << endl;
                        }
                        cout << "Emergency trips left: " << emergencyTripsLeft << endl;
                        cout << endl << "=" << setfill('=') << setw(20) << "=" << setfill(' ')<< endl;
}

void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount)
{
                        cout << "F" << floor << "-R" << room << ": ";
                        if (entityCount != 0)
                        {
                            for (int i = 0; i < entityCount; i++)
                            {
                                cout << getEntityName(roomEntities[floor-1][room-1][i]) << " ";
                            }
                            cout << endl;
                        }
                        else 
                        {
                            cout << "Nothing" << endl;
                        }
}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{ cout << " +";
		for (int i = 1; i < 44; i++)
		{
			cout << "-";		
		}
		cout << "+";
cout << endl;    
for (int i = 1; i < 24; i++)
		{
			cout << " -";		
		}
cout << endl;
	for (int i = 5; i > 0; i--) // floors
    {
        for (int j = 1; j <= 4; j++) // rooms
        {
            cout << " | ";
		    cout << "F" << i << "-R" << j;
			if (playerFloor == i && playerRoom == j)
			{
				cout << "\033[31m *X";	// adding red color
				cout << char(27) << "[0m";		
			}
			else 
			{
				cout << " []";
			}
        }
		
        cout << " | ";
		if (i == playerFloor)
		{
			cout << "<---- Here";		
		}
		cout << endl;
		for (int i = 1; i < 24; i++)
		{
			cout << " -";		
		}
		cout << endl;
	
    }
    cout << " +";
	for (int i = 1; i < 44; i++)
	{
		cout << "-";		
	}
	cout << "+" << endl;
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
    int d = 0; // done objectives
    int r = 0; // remaining objectives
    for (int i = 0; i < NUM_OBJECTIVES-2; i++)
    {
        if (objectives[i] && i == 0)
        {
            cout << i+1 << " Y: Master key" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 0)
        {
            cout << i+1 << " N: Master key" << endl;
            r++;
        }
        else if (objectives[i] && i == 1)
        {
            cout << i+1 << " Y: Clue digit 4" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 1)
        {
            cout << i+1 << " N: Clue digit 4" << endl;
            r++;
        }
        else if (objectives[i] && i == 2)
        {
            cout << i+1 << " Y: Clue digit 2" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 2)
        {
            cout << i+1 << " N: Clue digit 2" << endl;
            r++;
        }
        else if (objectives[i] && i == 3)
        {
            cout << i+1 << " Y: Clue digit 7" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 3)
        {
            cout << i+1 << " N: Clue digit 7" << endl;
            r++;
        }
        else if (objectives[i] && i == 4)
        {
            cout << i+1 << " Y: Cabinet Unlocked" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 4)
        {
            cout << i+1 << " N: Cabinet Unlocked" << endl;
            r++;
        }
        else if (objectives[i] && i == 5)
        {
            cout << i+1 << " Y: Train key" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 5)
        {
            cout << i+1 << " N: Train key" << endl;
            r++;
        }
        else if (objectives[i] && i == 6)
        {
            cout << i+1 << " Y: Fuse collected" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 6)
        {
            cout << i+1 << " N: Fuse collected" << endl;
            r++;
        }
        else if (objectives[i] && i == 7)
        {
            cout << i+1 << " Y: Fuse installed" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 7)
        {
            cout << i+1 << " N: Fuse installed" << endl;
            r++;
        }
        else if (objectives[i] && i == 8)
        {
            cout << i+1 << " Y: Lift pass collected" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 8)
        {
            cout << i+1 << " N: Lift pass collected" << endl;
            r++;
        }
        else if (objectives[i] && i == 9)
        {
            cout << i+1 << " Y: Lift 2 active" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 9)
        {
            cout << i+1 << " N: Lift 2 active" << endl;
            r++;
        }
        else if (objectives[i] && i == 10)
        {
            cout << i+1 << " Y: Passenger rescued" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 10)
        {
            cout << i+1 << " N: Passenger rescued" << endl;
            r++;
        }
        else if (objectives[i] && i == 11)
        {
            cout << i+1 << " Y: Cat carrier collected" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 11)
        {
            cout << i+1 << " N: Cat carrier collected" << endl;
            r++;
        }
        else if (objectives[i] && i == 12)
        {
            cout << i+1 << " Y: Cat secured" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 12)
        {
            cout << i+1 << " N: Cat secured" << endl;
            r++;
        }
        else if (objectives[i] && i == 13)
        {
            cout << i+1 << " Y: Train prepared" << endl;
            d++;
        }
        else if (objectives[i] == 0 && i == 13)
        {
            cout << i+1 << " N: Train prepared" << endl;
            r++;
        }
    }
    cout << endl << "=" << setfill('=') << setw(20) << "=" << setfill(' ') << endl;
    cout << "Done: " << d << "/" << NUM_OBJECTIVES-2 << endl;
    cout << "Remaining: " << r << "/" << NUM_OBJECTIVES-2 << endl;
    cout << "=" << setfill('=') << setw(20) << "=" << setfill(' ') << endl;  
}
