#include "level.h"
#include "util.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;
const int emergencyTrips = 3;
// loadBuildingMap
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

        int fi = -1; // floor indx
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
                    fi = fn - 1;
                    break;
                }
            }

            if (fi < 0 || fi >= NUM_FLOORS)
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
                        horizontalConn[fi][connIndex] = ch;
                        connIndex++;
                    }
                    if (ch == 'L' && (j + 1) < len && (line[j + 1] == '1' || line[j + 1] == '2') && connIndex < ROOMS_PER_FLOOR - 1)
                    {
                        connIndex++;
                    }
                    if (ch == 'L' && (j + 1) < len && (line[j + 1] != '1' && line[j + 1] != '2') && connIndex < ROOMS_PER_FLOOR - 1)
                    {
                        horizontalConn[fi][connIndex] = ch;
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
                if (entityCounts[fi][roomIdx] >= MAX_ENTITIES_PER_ROOM)
                {
                    continue;
                }
                roomEntities[fi][roomIdx][entityCounts[fi][roomIdx]] = c;
                entityCounts[fi][roomIdx]++;
            }
        }
    }
    file.close();
    return 1;
}
// loadInitialState
bool loadInitialState(const char* filename,int& playerFloor, int& playerRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    ifstream file(filename);
    if (!file.is_open()) 
    {
        return 0;
    }
    playerFloor = 0;
    playerRoom = 0;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    inventoryCount = 0;
    emergencyTripsLeft = emergencyTrips;
    for (int i = 0; i < NUM_OBJECTIVES; i++) 
    {
        objectives[i] = 0;
    }
    string line;
    while (getline(file, line)) 
    {
        while (!line.empty() && line[line.size() - 1] == '\r') 
        {
            line.erase(line.size() - 1);
        }
        if (line.empty()) 
        {
            continue;
        }
        size_t colon = line.find(':');
        if (colon == string::npos) 
        {
            continue;
        }
        char Key[50];
        char Value[50];
        string key = line.substr(0, colon);
        size_t i, j;
        for (i = 0; (i < key.length() && i < 49); i++)
        {
            Key[i] = key[i];
        }
        Key[i] = '\0';
        string value = line.substr(colon + 1);
        for (j = 0; (j < value.length() && j < 49); j++)
        {
            Value[j] = value[j];
        }
        Value[j] = '\0';
        trimWhitespace(Key);
        trimWhitespace(Value);
        key = Key;
        value = Value;
        if (key == "START_ROOM") 
        {
            if (value == "PLAYER_SELECTS") 
            {
                playerFloor = 0;
                playerRoom = 0;
            }
        }
        else if (key == "INITIAL_ENERGY") 
        {
            bool chk = 0;
            for (size_t i = 0; i < value.length(); i++)
            {
                if (value[i] < '0' || value[i] > '9')
                {
                    chk = 1;
                    break;
                }
            }
            if (chk)
            {
                return 0;
            }
            if (value == "")
            {
                return 0;
            }
            if (value.length() > 3)
            {
                return 0;
            }
            energy = stoi(value);
            energy = clampInt(energy, 0, MAX_ENERGY);
        }
        else if (key == "INITIAL_TIME") 
        {
            bool chk = 0;
            for (size_t i = 0; i < value.length(); i++)
            {
                if (value[i] < '0' || value[i] > '9')
                {
                    chk = 1;
                    break;
                }
            }
            if (chk)
            {
                return 0;
            }
            if (value == "")
            {
                return 0;
            }
            if (value.length() > 3)
            {
                return 0;
            }
            time = stoi(value);
            time = clampInt(time, 0, MAX_TIME);
        }
        else if (key == "INITIAL_SCORE") 
        {
            bool chk = 0;
            for (size_t i = 0; i < value.length(); i++)
            {
                if (value[i] < '0' || value[i] > '9')
                {
                    chk = 1;
                    break;
                }
            }
            if (chk)
            {
                return 0;
            }
            if (value == "")
            {
                return 0;
            }
            if (value.length() > 3)
            {
                return 0;
            }
            score = stoi(value);
            score = clampInt(score, 0, 520); // 520 in pdf
        }
        else if (key == "INITIAL_INVENTORY") 
        {
            inventoryCount = 0;
            if (value != "NONE" && !value.empty()) 
            {
                for (size_t i = 0; i < value.size() && inventoryCount < MAX_INVENTORY_CAPACITY; i++) 
                {
                    char ch = value[i];
                    if (ch != ' ' && ch != ',' && ch != '\t') 
                    {
                        inventory[inventoryCount] = ch;
                        inventoryCount++;
                    }
                }
            }
        }
        else if (key == "CLUES_COLLECTED") {
            if (value != "NONE" && !value.empty()) {
                if (value.find(ENT_CLUE_4) != string::npos) objectives[OBJ_CLUE_4] = 1;
                if (value.find(ENT_CLUE_2) != string::npos) objectives[OBJ_CLUE_2] = 1;
                if (value.find(ENT_CLUE_7) != string::npos) objectives[OBJ_CLUE_7] = 1;
            }
        }
        else if (key == "PASSENGER_RESCUED") {
            objectives[OBJ_PASSENGER_RESCUED] = (value == "YES");
        }
        else if (key == "CAT_RESCUED") {
            objectives[OBJ_CAT_SECURED] = (value == "YES");
        }
        else if (key == "CABINET_UNLOCKED") {
            objectives[OBJ_CABINET_UNLOCKED] = (value == "YES");
        }
        else if (key == "TRAIN_KEY_COLLECTED") {
            objectives[OBJ_TRAIN_KEY] = (value == "YES");
        }
        else if (key == "FUSE_INSTALLED") {
            objectives[OBJ_FUSE_INSTALLED] = (value == "YES");
        }
        else if (key == "LIFT_PASS_COLLECTED") {
            objectives[OBJ_LIFT_PASS] = (value == "YES");
        }
        else if (key == "TRAIN_PREPARED") {
            objectives[OBJ_TRAIN_PREPARED] = (value == "YES");
        }
    }

    file.close();
    return 1;
}
//validateStartingRoom
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if(startFloor < 1 || startFloor > NUM_FLOORS)
    {
        return 0;
    }
    if(startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
    {
        return 0;
    } 
    int fi = startFloor - 1; 
    char lc; // left room connections
    char rc; // right room connections
    int r = startRoom;
    int ri = r -1;
    do
    {
        if (r == 1)
        {
            return 1;
        }
        if ((r == 2 || r == 3) && (startFloor == 1 || startFloor == 2))
        {
            return 1;
        }
        if ((r == 4) && (startFloor == 2 || startFloor == 4 || startFloor == 5))
        {
            return 1;
        } 
        lc = horizontalConn[fi][ri - 1];
        if ( lc == CONN_DOOR ||  lc == CONN_WINDOW)
        {
        
        ri--;
        r = ri+1;
        }
        else
        {
            break;
        }
    }
    while( ri > 0 );
    if (r == 1)
    {
        return 1;
    }
    if ((r == 2 || r == 3) && (startFloor == 1 || startFloor == 2))
    {
        return 1;
    }
    if ((r == 4) && (startFloor == 2 || startFloor == 4 || startFloor == 5))
    {
        return 1;
    } 
    ri = startRoom - 1;
    r = startRoom;
    while( ri < ROOMS_PER_FLOOR - 1)
    {
        if (r == 1)
        {
            return 1;
        }
        if ((r == 2 || r == 3) && (startFloor == 1 || startFloor == 2))
        {
            return 1;
        }
        if ((r == 4) && (startFloor == 2 || startFloor == 4 || startFloor == 5))
        {
            return 1;
        } 
        rc = horizontalConn[fi][ri];
        if (rc == CONN_DOOR ||  rc == CONN_WINDOW)
        {
            ri++;
            r = ri+1;
        }
        else 
        {
            break;
        }
    }
    if (r == 1)
    {
        return 1;
    }
    if ((r == 2 || r == 3) && (startFloor == 1 || startFloor == 2))
    {
        return 1;
    }
    if ((r == 4) && (startFloor == 2 || startFloor == 4 || startFloor == 5))
    {
        return 1;
    } 
    return 0;
}
// getEntityName
const char* getEntityName(char entitySymbol)
{
    if (entitySymbol=='<')
    {
        return "Master Key";
    }
    else if(entitySymbol==')')
    {
        return "Energy Pack";
    }
    else if (entitySymbol=='%')
    {
        return "Medical Kit";
    }
    else if (entitySymbol=='@')
    {
        return "Cat Carrier";
    }
    else if (entitySymbol=='^')
    {
        return "Train/Cabinet Key";
    }
    else if (entitySymbol=='*')
    {
        return "Fuse";
    }
    else if (entitySymbol=='(')
    {
        return "Lift Pass";
    }
    else if (entitySymbol=='$')
    {
        return "Emergency Access Card";
    }
    else if (entitySymbol==';')
    {
        return "Control Panel";
    }
    else if (entitySymbol=='~')
    {
        return "Cat";
    }
    else if (entitySymbol=='&')
    {
        return "Observation Token";
    }
    else if (entitySymbol=='!')
    {
        return "Injured Passenger";
    }
    else if (entitySymbol=='4')
    {
        return "Clue Digit 4";
    }
    else if(entitySymbol=='2')
    {
        return "Clue Digit 2";
    }
    else if (entitySymbol=='7')
    {
        return "Clue Digit 7";
    }
    else if (entitySymbol=='\\')
    {
        return "Emergency Tool Kit";
    }
    else 
    {
        return "None";
    }
}
