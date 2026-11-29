#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
using namespace std;

static void printBar(int value, int maxValue) {
    int num = 0;
    if (maxValue>0) {
        num = value * 10/ maxValue;
        num = clampInt(num, 0, 10);
    }
         cout << "[";
        for (int i = 0; i < 10; i++) {
         cout << (i < num ? '#' : '.');
    }
    cout << "] " << value << "/" << maxValue;
}

static bool isClueSymbol(char c) {
    return c==ENT_CLUE_2 || c==ENT_CLUE_4 || c==ENT_CLUE_7;
}

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
 int emergencyTripsLeft) {

    cout << "-------------STATUS---------------" << endl;
    cout << "Location : F" << playerFloor << "- R" << playerRoom << "(" << getRoomName(playerFloor , playerRoom) << ")" << endl;
    cout << "Energy :" << endl;
    printBar(energy, MAX_ENERGY);
    cout << "Time :" << endl;
    printBar(time, MAX_TIME);
    cout << "Score :"  << score << " / " << MAX_SCORE << endl;
    cout << "Lift 2 emergency trips left :" << emergencyTripsLeft << endl;
    cout << "Inventory (" << inventoryCount << "/" << MAX_INVENTORY_CAPACITY << ")" << endl;
    if (inventoryCount==0)
        cout << "Empty" << endl;
    for (int i = 0; i < inventoryCount; i++) {
        cout << " [" << inventory[i] << " " << getEntityName(inventory[i]) << "]";
    }
    cout << "+---------------------------------+" << endl;
 }

void renderRoomDetails(int floor, int room,  const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCount) {
    cout << "You are in floor " << floor << "- room " << room << getRoomName(floor, room) << "." << endl;
    int a = 0;
        for (int i = 0; i < entityCount; i++) {
        char symbol = roomEntities[floor - 1][room - 1][i];
        if (isClueSymbol(symbol)) 
            continue;
        if (a == 0) 
            cout << "You can see: " << endl;
        cout << "   " << symbol << "  " << getEntityName(symbol) << endl;
        a++;
    }
    if (a == 0) {
        cout << "Nothing obvious here (try 'inspect')." << endl;
    }
}

void renderAsciiBuilding(int playerFloor, int playerRoom) {
    cout << "BUILDING MAP" << endl;
    cout << "([ ] room, [*] you)" << endl;
    for (int f = NUM_FLOORS; f >= 1; f--) {
        cout << "  F" << f << " ";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            bool a = (f == playerFloor && r == playerRoom);
                cout << (a ? "[*] R" : "[ ] R") << r << "  ";
        }
        cout << endl;
    }
    cout << " Stairs: F1-R1/F2-R1, F2-R1/F3-R1, F4-R1/F5-R1" << endl;
    cout << " Lift 1: F1,F2 (R2/R3)   Lift 2: F2-R4, F4-R4, F5-R4" << endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]) {
    printHeader("OBJECTIVES");
    for (int i = 0; i < NUM_OBJECTIVES - 2; i++) {
        cout << " [" << (objectives[i] ? 'x' : ' ') << "] " << getObjectiveName(i) << endl;
    }
}