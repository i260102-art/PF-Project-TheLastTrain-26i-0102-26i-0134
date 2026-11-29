#include "level.h"
#include "physics.h"
#include "util.h"
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cctype>
using namespace std;

static const char* ROOM_NAMES[NUM_FLOORS][ROOMS_PER_FLOOR] = {
    { "Entrance Lobby", "Reception", "Waiting Area", "Utility Room" },
    { "Lounge", "Archive", "Lab", "Meeting Room" },
    { "Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room" },
    { "First Aid Station", "Medical Room", "Maintenance Corridor", "Office" },
    { "Security Room", "Train Boarding Platform", "Storage Room", "Observation Deck" }
};

static const char* OBJECTIVE_NAMES[NUM_OBJECTIVES] = {
    "Master Key collected", "Clue digit 4 found", "Clue digit 2 found", "Clue digit 7 found",
    "Cabinet unlocked (code 427)", "Train Key acquired", "Fuse collected", "Fuse installed at Control Panel",
    "Lift Pass collected", "Lift 2 fully operational", "Passenger rescued", "Cat Carrier collected",
    "Cat secured", "Train prepared and boarded", "Mission won", "Mission failed"
};

const char* getRoomName(int floor, int room) {
    if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR)
        return "Invalid";
    return ROOM_NAMES[floor - 1][room - 1];
}

const char* getObjectiveName(int objectiveIndex) {
    if (objectiveIndex < 0 || objectiveIndex >= NUM_OBJECTIVES)
        return "Invalid";
    return OBJECTIVE_NAMES[objectiveIndex];
}

const char* getEntityName(char entitySymbol) {
    switch (entitySymbol) {
        case ENT_MASTER_KEY:        
            return "Master Key";
        case ENT_ENERGY_PACK:      
            return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT:
            return "Emergency Toolkit";
        case ENT_CLUE_4:           
            return "Clue Digit 4";
        case ENT_FUSE:             
            return "Fuse";
        case ENT_CAT:              
            return "Cat";
        case ENT_CONTROL_PANEL:     
            return "Control Panel";
        case ENT_LIFT_PASS:         
            return "Lift Pass";
        case ENT_PASSENGER:         
            return "Injured Passenger";
        case ENT_MEDICAL_KIT:      
            return "Medical Kit";
        case ENT_EMERGENCY_CARD:    
            return "Emergency Access Card";
        case ENT_CLUE_2:            
            return "Clue Digit 2";
        case ENT_CLUE_7:            
            return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: 
            return "Cabinet or the Train Key";
        case ENT_CAT_CARRIER:       
            return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: 
            return "Observation Token";
        default:                   
            return "Invalid";
    }
}

static bool isEntitySymbol(char c) {
    if (c == '\0') 
        return false;
    return strchr("<)\\4*~;(!%$27^@&", c) != nullptr;
}

static int findLabel(const char* line, int floor, int room) {
    char pattern[6];
    pattern[0] = 'F';
    pattern[1] = (char)('0' + floor);
    pattern[2] = '-';
    pattern[3] = 'R';
    pattern[4] = (char)('0' + room);
    pattern[5] = '\0';
    const char* found = strstr(line, pattern);
    if (found == nullptr)
        return -1;
    return (int)(found - line);
}

static bool readFloorLabels(const char* line, int floor, int labelPos[ROOMS_PER_FLOOR]) {
    for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
        labelPos[r - 1] = findLabel(line, floor, r);
        if (labelPos[r - 1] < 0) 
           return false;
    }
    return true;
}

static char parseConnector(const char* line, int from, int to) {
    char b[MAX_NAME_LEN];
    int n = 0;
    for (int i = from; i < to && line[i] != '\0' && n < MAX_NAME_LEN - 1; i++) {
        b[n++] = line[i];
    }
    b[n] = '\0';
    trimWhitespace(b);

    if (b[0] == '\0' || b[1] != '\0') 
        return CONN_NONE; 
    if (b[0] == CONN_DOOR || b[0] == CONN_WINDOW || b[0] == CONN_LOCKED_DOOR || b[0] == CONN_SOLID_WALL) {
        return b[0];
    }
    return CONN_NONE;
}

static void parseEntityLine(const char* line, int floor, const int labelPos[ROOMS_PER_FLOOR], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
 int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    int lineLen = (int) strlen(line);
    for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
        int start = labelPos[r] - 2;
        if (start < 0)
            start = 0;

        int end = lineLen;
        if (r < ROOMS_PER_FLOOR - 1) {
            end = labelPos[r + 1] - 2;
        } else {
            for (int i = labelPos[r]; i < lineLen; i++) {
                if (line[i] == '|') {
                     end = i; break; 
                }
            }
        }

        for (int i = start; i < end && i < lineLen; i++) {
            if (isEntitySymbol(line[i]) && entityCounts[floor - 1][r] < MAX_ENTITIES_PER_ROOM) {
                roomEntities[floor - 1][r][entityCounts[floor - 1][r]] = line[i];
                entityCounts[floor - 1][r]++;
            }
        }
    }
}

static void addSecondEnergyPack(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    int count = entityCounts[0][3];
    int pack = 0;
    for (int i = 0; i < count; i++) {
        if (roomEntities[0][3][i] == ENT_ENERGY_PACK) 
        pack++;
    }
    if (pack == 1 && count < MAX_ENTITIES_PER_ROOM) {
        roomEntities[0][3][count] = ENT_ENERGY_PACK;
        entityCounts[0][3] = count + 1;
    }
}

bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
     if (filename==nullptr)
         return false;
    ifstream in(filename);
    if (!in.is_open())
         return false;

    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++) 
            horizontalConn[i][j] = CONN_NONE;
        for (int k = 0; k < ROOMS_PER_FLOOR; k++) {
            entityCounts[i][k] = 0;
            for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++) 
            roomEntities[i][k][e] = ENT_NONE;
        }
    }

    char* line = new char[MAX_LINE_LEN];   
    int labelPos[ROOMS_PER_FLOOR];
    int a = 0;                  
    int b = 0;

    while (in.getline(line, MAX_LINE_LEN)) {
        if (a > 0) {
            parseEntityLine(line, a, labelPos, roomEntities, entityCounts);
            a = 0;
            continue;
        }
        for (int i = 1; i <= NUM_FLOORS; i++) {
            if (readFloorLabels(line, i, labelPos)) {
                for (int c = 0; c < ROOMS_PER_FLOOR - 1; c++) {
                    horizontalConn[i - 1][c] =
                        parseConnector(line, labelPos[c] + 5, labelPos[c + 1]);
                }
                a = i;
                b++;
                break;
            }
        }
    }

    delete[] line;
    in.close();

    if (b != NUM_FLOORS) 
       return false; 
    addSecondEnergyPack(roomEntities, entityCounts);
    return true;
}

static bool parseNonNegativeInt(const char* text, int& outValue) {
    if (text == nullptr || text[0] == '\0') 
        return false;
    long v = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) 
            return false;
        v = v* 10 + (text[i] - '0');
        if (v > 100000) 
            return false;
    }
    outValue = (int)v;
    return true;
}

static void setFlag(bool objectives[NUM_OBJECTIVES], int index, const char* value) {
    objectives[index] = stringEquals(value, "YES");
}

bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom,int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft) {
    if (filename == nullptr) 
        return false;

    ifstream in(filename);
    if (!in.is_open()) 
        return false;

    (void)playerFloor;
    (void)playerRoom;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    inventoryCount = 0;
    emergencyTripsLeft = 0;
    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
        inventory[i] = ENT_NONE;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
        objectives[i] = false;

  
    char* line = new char[MAX_LINE_LEN];
    bool k = true;

    while (k && in.getline(line, MAX_LINE_LEN)) {
        char* colon = std::strchr(line, ':');
        if (colon == nullptr) 
            continue;       
        *colon = '\0';
        char* key = line;
        char* value = colon + 1;
        trimWhitespace(key);
        trimWhitespace(value);

        if (stringEquals(key, "INITIAL_ENERGY")) {
            k = parseNonNegativeInt(value, energy);
        } else if (stringEquals(key, "INITIAL_TIME")) {
            k = parseNonNegativeInt(value, time);
        } else if (stringEquals(key, "INITIAL_SCORE")) {
            k = parseNonNegativeInt(value, score);
        } else if (stringEquals(key, "PASSENGER_RESCUED")) {
            setFlag(objectives, OBJ_PASSENGER_RESCUED, value);
        } else if (stringEquals(key, "CAT_RESCUED")) {
            setFlag(objectives, OBJ_CAT_SECURED, value);
        } else if (stringEquals(key, "CABINET_UNLOCKED")) {
            setFlag(objectives, OBJ_CABINET_UNLOCKED, value);
        } else if (stringEquals(key, "TRAIN_KEY_COLLECTED")) {
            setFlag(objectives, OBJ_TRAIN_KEY, value);
        } else if (stringEquals(key, "FUSE_INSTALLED")) {
            setFlag(objectives, OBJ_FUSE_INSTALLED, value);
        } else if (stringEquals(key, "LIFT_PASS_COLLECTED")) {
            setFlag(objectives, OBJ_LIFT_PASS, value);
        } else if (stringEquals(key, "TRAIN_PREPARED")) {
            setFlag(objectives, OBJ_TRAIN_PREPARED, value);
        }
    }

    delete[] line;
    in.close();

    if (!k) 
        return false;
    energy = clampInt(energy, 0, MAX_ENERGY);
    time = clampInt(time, 0, MAX_TIME);
    return true;
}
    
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {
    if (startFloor < 1 || startFloor > NUM_FLOORS)
        return false;
    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR) 
        return false;

    bool visited[NUM_FLOORS][ROOMS_PER_FLOOR] = { { false } };
    int queueFloor[TOTAL_ROOMS];
    int queueRoom[TOTAL_ROOMS];
    int p = 0;
    int m = 0;

    visited[startFloor - 1][startRoom - 1] = true;
    queueFloor[m] = startFloor;
    queueRoom[m] = startRoom;
    m++;

    while (p < m) {
        int f = queueFloor[p];
        int r = queueRoom[p];
        p++;

        for (int tf = 1; tf <= NUM_FLOORS; tf++) {
            for (int tr = 1; tr <= ROOMS_PER_FLOOR; tr++) {
                char connType;
                if (!visited[tf - 1][tr - 1] &&
                    isDirectlyConnected(f, r, tf, tr, horizontalConn, connType)) {
                    visited[tf - 1][tr - 1] = true;
                    queueFloor[m] = tf;
                    queueRoom[m] = tr;
                    m++;
                }
            }
        }
    }
    return m == TOTAL_ROOMS;
}

