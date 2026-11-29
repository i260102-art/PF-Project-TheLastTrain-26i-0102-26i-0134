#include "physics.h"
#include "util.h"

static bool roomInRange(int floor, int room) {
    return floor >= 1 && floor <= NUM_FLOORS && room >= 1 && room <= ROOMS_PER_FLOOR;
}

static bool stairsExist(int FloorA, int FloorB){
    int a=0;
    int b=0;
    if (FloorA < FloorB){
        a = FloorA;
        b = FloorB;
    } else {
        b = FloorA;
        a = FloorB;
    }
    if (b-a != 1)
        return false;
    return a==1 || a==2 || a==4;
}

static bool inLift1Shaft(int floor, int room) {
    return (floor==1 || floor==2) && (room==2 || room==3);
}

static bool inLift2Shaft(int floor, int room) {
    return (floor==2 || floor==4 || floor==5) && room==4;
}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char& outConnType) {
    outConnType = CONN_NONE;
    if (!roomInRange(fromF, fromR) || !roomInRange(toF, toR))
       return false;
    if (fromF == toF && fromR == toR) 
       return false;
    
    if (fromF == toF && (fromR - toR == 1 || toR - fromR == 1)) {
        int a = (fromR < toR) ? fromR : toR;
        char b = horizontalConn[fromF - 1][a - 1];
        outConnType = b;
        return b == CONN_DOOR || b == CONN_WINDOW || b == CONN_LOCKED_DOOR;
    }

    if (fromR == 1 && toR == 1 && stairsExist(fromF, toF)) {
        outConnType = CONN_STAIRS;
        return true;
    }

    if (fromF != toF && inLift1Shaft(fromF, fromR) && inLift1Shaft(toF, toR)) {
        outConnType = CONN_LIFT1;
        return true;
    }

    if (fromF != toF && inLift2Shaft(fromF, fromR) && inLift2Shaft(toF, toR)) {
        outConnType = CONN_LIFT2;
        return true;
    }

    return false;
}
bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
    int emergencyTripsLeft, bool lift2Operational) {
    if (!roomInRange (targetFloor,targetRoom))
        return false;
    if (connType==CONN_DOOR || connType==CONN_WINDOW || connType==CONN_STAIRS || connType==CONN_LIFT1){
        return true;
    }
    if (connType == CONN_LOCKED_DOOR) {
        return hasItem(inventory, inventoryCount,ENT_MASTER_KEY);
    }
    if (connType==CONN_LIFT2){
        return lift2Operational || emergencyTripsLeft > 0;
    }
    return false;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
    energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
time = clampInt(time + deltaTime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int deltaScore) {
    score = score + deltaScore;
     if (score<0)
        score=0;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) {
    for (int i = 0; i < inventoryCount; i++) {
        if (inventory[i] == itemSymbol)
            return true;
    }
    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {
    if (itemSymbol == ENT_NONE){
        return false;
    }
    if (inventoryCount < 0 || inventoryCount >= MAX_INVENTORY_CAPACITY){
        return false;
    }
    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;
    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {
    for (int i = 0; i < inventoryCount; i++) {
        if (inventory[i] == itemSymbol) {
            for (int j = i; j < inventoryCount - 1; j++) {
                inventory[j] = inventory[j + 1]; 
            }
            inventoryCount--;
            return true;
        }
    }
    return false;
}