#include "switches.h"
#include "util.h"
#include "physics.h"

// Door lock mechanics, lifts, and cabinet verification without structures
bool canUseLift1(int fromFloor, int toFloor) {
    bool a = (fromFloor == 1 || fromFloor == 2);
    bool b = (toFloor == 1 || toFloor == 2);
    return a && b && fromFloor != toFloor;
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft) {
    bool c = (fromFloor == 2 || fromFloor == 4 || fromFloor == 5);
    bool d = (toFloor == 2 || toFloor == 4 || toFloor == 5);
    if (!c || !d || fromFloor == toFloor) 
       return false;
    return lift2Operational || emergencyTripsLeft > 0;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount) {
    return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score) {
    if (objectives[OBJ_FUSE_INSTALLED]) 
       return false;
    if (!removeItem(inventory, inventoryCount, ENT_FUSE)) 
       return false;
    objectives[OBJ_FUSE_INSTALLED] = true;
    applyScoreDelta(score, SCORE_INSTALL_FUSE);
    return true;
}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]) {
    if (enteredCode == nullptr) 
       return false;
    if (!stringEquals(enteredCode, "427"))
       return false;
    return objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7];
}