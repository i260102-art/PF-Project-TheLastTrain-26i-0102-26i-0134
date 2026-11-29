#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include<iostream>
#include<iomanip>
using namespace std;
// Modular simulation loop using primitive variables
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
    if(energy<=0||time<=0||objectives[OBJ_MISSION_WON])
    return true;
return false;
}
bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
                          {
                            energy=energy+COST_INSPECT_ENERGY;
                            time=time+COST_INSPECT_TIME;
                            energy=clampInt(energy, 0, 100);
                            time=clampInt(time, 0, MAX_TIME);
                            cout<<"You inspect the room and Items found:"<<endl;
                            for(int k=0; k<entityCount; k++){
                              cout<<roomEntities[currentFloor-1][currentRoom-1][k];
                              char item=roomEntities[currentFloor-1][currentRoom-1][k];
                              if(item==ENT_CLUE_4 && !objectives[OBJ_CLUE_4]){
                                objectives[OBJ_CLUE_4]=true;
                                score=score+SCORE_CLUE_FOUND;
                              }
                              if(item==ENT_CLUE_2 && !objectives[OBJ_CLUE_2]){
                                objectives[OBJ_CLUE_2]=true;
                                score=score+SCORE_CLUE_FOUND;
                              }
                              if(item==ENT_CLUE_7 && !objectives[OBJ_CLUE_7]){
                                objectives[OBJ_CLUE_7]=true;
                                score=score+SCORE_CLUE_FOUND;
                              }
                            }
                            return true;
                          }
 static void removeEntityAt(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int f, int r, int& count, int pos){
                              for(int i=pos; i<count-1; i++){
                                roomEntities[f][r][i]=roomEntities[f][r][i+1];
                              }
                              count--;
                            }
 bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                        bool objectives[NUM_OBJECTIVES]) {
                          int found=-1;
                          for(int k=0; k<entityCount; k++){
                            if(roomEntities[currentFloor-1][currentRoom-1][k]==itemSymbol){
                              found=k;
                              break;
                            
                            }
                          }
                          if(found==-1){
                            cout<<"Item is not found here."<<endl;
                            return false;
                          }
                          if(itemSymbol==ENT_CAT||itemSymbol==ENT_PASSENGER||itemSymbol==ENT_CONTROL_PANEL||itemSymbol==ENT_CABINET_TRAIN_KEY
                          ||itemSymbol==ENT_CLUE_4||itemSymbol==ENT_CLUE_2||itemSymbol==ENT_CLUE_7   ){
                            cout<<"These items cannot be picked up."<<endl;
                            return false;
                          }
                          if(itemSymbol==ENT_ENERGY_PACK){
                            energy=clampInt(energy+BONUS_ENERGY_PACK, 0, 100);
                            removeEntityAt(roomEntities, currentFloor-1, currentRoom-1, entityCount, found);
                            cout<<"Energy Packed used. Energy has restored."<<endl;
                            return true;
                          }
                        if(itemSymbol==ENT_EMERGENCY_TOOLKIT){
                            energy=clampInt(energy+BONUS_EMERGENCY_TOOLKIT, 0, 100);
                            removeEntityAt(roomEntities, currentFloor-1, currentRoom-1, entityCount, found);
                            cout<<"Emergency Toolkit used. Energy has restored."<<endl;
                            return true;
                          }
                        if(itemSymbol==ENT_OBSERVATION_TOKEN){
                            time=clampInt(time+BONUS_OBSERVATION_TOKEN, 0, MAX_TIME);
                            removeEntityAt(roomEntities, currentFloor-1, currentRoom-1, entityCount, found);
                            cout<<"Observation Token used. Time has restored."<<endl;
                            return true;
                          }
                          if(inventoryCount>=MAX_INVENTORY_CAPACITY){
                            cout<<"Inventory is full."<<endl;
                            return false;
                          }
                          inventory[inventoryCount]=itemSymbol;
                          inventoryCount++;
                           removeEntityAt(roomEntities, currentFloor-1, currentRoom-1, entityCount, found);
                           energy=clampInt(energy+COST_ITEM_PICKUP_ENERGY, 0 ,100);
                           time=clampInt(time+COST_ITEM_PICKUP_TIME, 0, MAX_TIME);
                           if(itemSymbol==ENT_MASTER_KEY) {
                            objectives[OBJ_MASTER_KEY]=true;
                            score=score+SCORE_KEY_COLLECT;
                           }    
                           if(itemSymbol==ENT_FUSE) {
                            objectives[OBJ_FUSE_COLLECTED]=true;
                           }                                                                                                                                                                                                                                                            
                          if(itemSymbol==ENT_LIFT_PASS) {
                            objectives[OBJ_LIFT_PASS]=true;
                            score=score+SCORE_LIFT_PASS;
                          }
                          if(itemSymbol==ENT_CAT_CARRIER){
                            objectives[OBJ_CAT_CARRIER]=true;
                          }
                          cout<<"Item Collected."<<endl;
                          return true;
                          }
 bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]) {
                        int found=-1;
                        for(int i=0; i<inventoryCount; i++){
                          if(inventory[i]==itemSymbol){
                          found=i;
                        break;
                          }
                        }
                        if(found==-1){
                          cout<<"You do not have that item."<<endl;
                          return false;
                        }
                        if(itemSymbol==ENT_MEDICAL_KIT){
                          if(currentFloor!=4||currentRoom!=1){
                            cout<<"Medical Kit can only be used in F4-R1."<<endl;
                            return false;
                          }
                          objectives[OBJ_PASSENGER_RESCUED] = true;
        score = score + SCORE_RESCUE_PASSENGER;
        cout << "Passenger rescued!" << endl;
    } 
                    else if  (itemSymbol == ENT_CAT_CARRIER) {
        if (currentFloor != 3 || currentRoom != 3) {
            cout << "The Cat Carrier can only be used in F3-R3." << endl;
            return false;
        }
                          objectives[OBJ_CAT_SECURED]=true;
                          score=score+SCORE_SECURE_CAT;
                          cout<<"Cat is Secured now!"<<endl;
                        }
                        else if(itemSymbol==ENT_FUSE){
                          if(currentFloor!=3||currentRoom!=4){
                            cout<<"Fuse can only be installed in F3-R4."<<endl;
                            return false;
                          }
                          objectives[OBJ_FUSE_INSTALLED]=true;
                          score=score+SCORE_INSTALL_FUSE;
                          cout<<"Fuse installed at the control panel."<<endl;
                        }
                        else
                        {
                          cout<<"This item cannot be used."<<endl;
                          return false;
                        }
                        for(int i=found; i<inventoryCount-1; i++){
                          inventory[i]=inventory[i+1];
                        }
                        inventoryCount--;
                        inventory[inventoryCount]=ENT_NONE;
                        energy=clampInt(energy+COST_ITEM_USE_ENERGY, 0, 100);
                        time=clampInt(time+COST_ITEM_USE_TIME, 0, MAX_TIME);
                        return true;
                      }
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
                                  if(currentFloor!=5||currentRoom!=1){
                                    cout<<"The cabinet is in F5-R1."<<endl;
                                  return false;                              
                                  }
                                  if(objectives[OBJ_CABINET_UNLOCKED]){
                                    cout<<"Cabinet is already unlocked."<<endl;
                                    return false;
                                  }
                                  if(!objectives[OBJ_CLUE_4]||!objectives[OBJ_CLUE_2]||!objectives[OBJ_CLUE_7])
                                  {
                                    cout<<"You have not found all the clues yet."<<endl;
                                    return false;
                                  }
                                  if(!stringEquals(code, "427")){
                                  cout<<"This is wrong code. Cabinet stays locked."<<endl;
                                return false;
                                  }
                                  objectives[OBJ_CABINET_UNLOCKED]=true;
                                  score=score+SCORE_CABINET_UNLOCK;
                                  objectives[OBJ_TRAIN_KEY]=true;
                                  score=score+SCORE_TRAIN_KEY;
                                  int found=-1;
                                  for(int i=0; i<entityCount; i++){
                                    if(roomEntities[currentFloor-1][currentRoom-1][i]==ENT_CABINET_TRAIN_KEY){
                                      found=i; 
                                      break;
                                    }
                                  }
                                  if(found!=-1){
                                  for(int i=found; i<entityCount-1; i++ ){
                                roomEntities[currentFloor-1][currentRoom-1][i]=roomEntities[currentFloor-1][currentRoom-1][i+1];
                                }
                                entityCount--;
                                roomEntities[currentFloor-1][currentRoom-1][entityCount]=ENT_NONE;
                              }
                              cout<<"Cabinet unlocked! You got the train key."<<endl;
                              return true;
                                }
 bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){
                        if(targetFloor<1||targetFloor>NUM_FLOORS||targetRoom<1||targetRoom>ROOMS_PER_FLOOR){
                          cout<<"Invalid room"<<endl;
                          return false;
                        
                        }
                        if(targetFloor==currentFloor&&targetRoom==currentRoom){
                          cout<<"You are already in this room."<<endl;
                          return false;
                        }
                        char connType=CONN_NONE;
                        if(!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, connType)){
                          cout<<"There is no direct path to that room."<<endl;
                          return false;
                        }
                        if(!canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)){
                          cout<<"You cannot go there right now."<<endl;
                          return false;
                        }
                        int deltaEnergy=COST_MOVE_ORDINARY_ENERGY;
                        int deltaTime=COST_MOVE_ORDINARY_TIME;
                        if(targetFloor!=currentFloor){
                          if(!(currentRoom==1 && targetRoom==1)){
                            deltaEnergy=COST_MOVE_LIFT_ENERGY;
                            deltaTime=COST_MOVE_LIFT_TIME;
                            if(currentRoom==4 && targetRoom==4 && !lift2Operational){
                              emergencyTripsLeft--;
                            }
                          }
                        }
                        else if(connType==CONN_WINDOW){
                          deltaEnergy=COST_MOVE_WINDOW_ENERGY;
                          deltaTime=COST_MOVE_WINDOW_TIME;
                        }
                        applyResourceDelta(energy, time, deltaEnergy, deltaTime);
                        currentFloor=targetFloor;
                        currentRoom=targetRoom;
                        cout<<"Moved to F"<<currentFloor<<"-R"<<currentRoom<<"."<<endl;
                        return true;
                       }
                       void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
                    char command[MAX_NAME_LEN];
                    bool gameOver=false;
                    while(!gameOver) {
                      renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
                      cout<<"Command(type help):";
                      if(!(cin>>setw(MAX_NAME_LEN)>>command)){
                        cout<<"Input closed. Exiting."<<endl;
                        return;
                      }
                      bool lift2Operational=objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
                      objectives[OBJ_LIFT2_ACTIVE]=lift2Operational;
                      if(stringEquals(command, "move")) {
                        int targetFloor, targetRoom;
                        if(!(cin>>targetFloor>>targetRoom)) {
                          cin.clear();
                          cin.ignore(MAX_LINE_LEN, '\n');
                          cout<<"Usage:move <floor> <room>"<<endl;
                        }
                        else
                        {
                           handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom,
                                  energy, time, horizontalConn, inventory, inventoryCount,
                                  emergencyTripsLeft, lift2Operational);
                        }
                      }
                        else if(stringEquals(command, "inspect")){
                          handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities,
                                 entityCounts[playerFloor - 1][playerRoom - 1],
                                 objectives, score);

                        }
                        else if(stringEquals(command, "collect")) {
                          char itemSymbol;
                          if(!(cin>>itemSymbol)){
                            cin.clear();
                          cin.ignore(MAX_LINE_LEN, '\n');
                          cout<<"Usage: collect <item symbol>"<<endl;
                          }
                          else if (handleCollectCommand(itemSymbol, playerFloor, playerRoom,
                                            energy, time, score, roomEntities,
                                            entityCounts[playerFloor - 1][playerRoom - 1],
                                            inventory, inventoryCount, objectives)) {
                                              if(itemSymbol==ENT_EMERGENCY_CARD){
                                                emergencyTripsLeft=3;
                                              }
                                            }
                        }
                        else if(stringEquals(command, "use")){
                          char itemSymbol;
                          if(!(cin>>itemSymbol)){
                            cin.clear();
                          cin.ignore(MAX_LINE_LEN, '\n');
                          cout<<"Usage: use <item symbol"<<endl;
                        }
                        else 
                        {
                          handleUseCommand(itemSymbol, playerFloor, playerRoom, energy, time, score,
                                 inventory, inventoryCount, objectives);
                        }
                      }
                      else if(stringEquals(command, "unlock")){
                        char code[MAX_NAME_LEN];
                        if(!(cin>>setw(MAX_NAME_LEN)>>code)) {
                          cin.clear();
                          cin.ignore(MAX_LINE_LEN, '\n');
                          cout<<"Usage: unlock <code>"<<endl;
                      

                        }
                        else {
                          handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score,
                                           roomEntities,
                                           entityCounts[playerFloor - 1][playerRoom - 1]);
                        }
                      }
                      else if(stringEquals(command, "board")){
                      if (playerFloor == 5 && playerRoom == 2 &&
                objectives[OBJ_TRAIN_KEY] && objectives[OBJ_PASSENGER_RESCUED] &&
                objectives[OBJ_CAT_SECURED]) {
                objectives[OBJ_TRAIN_PREPARED] = true;
                score = score + SCORE_PREPARE_TRAIN;
                objectives[OBJ_MISSION_WON] = true;
                score = score + SCORE_MISSION_VICTORY;
                cout << "Train prepared and boarded!" << endl;
            } else {
                cout << "You cannot board yet. Need Train Key, Passenger and Cat, at F5-R2." << endl;
            }
        } else if (stringEquals(command, "save")) {
            if (saveGameStateToFile("./out/savegame.txt", playerFloor, playerRoom,
                                    energy, time, score, inventory, inventoryCount,
                                    objectives, emergencyTripsLeft,
                                    roomEntities, entityCounts)) {
                cout << "Game saved." << endl;
            } else {
                cout << "Could not save the game." << endl;
            }
        } else if (stringEquals(command, "load")) {
            if (loadGameStateFromFile("./out/savegame.txt", playerFloor, playerRoom,
                                      energy, time, score, inventory, inventoryCount,
                                      objectives, emergencyTripsLeft,
                                      roomEntities, entityCounts)) {
                cout << "Game loaded." << endl;
            } else {
                cout << "Could not load the game." << endl;
            }
        } else if (stringEquals(command, "map")) {
            renderAsciiBuilding(playerFloor, playerRoom);
        } else if (stringEquals(command, "objectives")) {
            renderObjectivesChecklist(objectives);
        } else if (stringEquals(command, "help")) {
            cout << "Commands: move <f> <r>, inspect, collect <x>, use <x>, unlock <code>,\n"
                 << "          board, save, load, map, objectives, quit" << endl;
        } else if (stringEquals(command, "quit")) {
            cout << "Game ended by player." << endl;
            return;
        } else {
            cout << "Unknown command. Type help." << endl;
        }

        
        if (checkEndConditions(energy, time, objectives)) {
            gameOver = true;
        }
    }

    
    bool victory = objectives[OBJ_MISSION_WON];
    if (!victory) {
        objectives[OBJ_MISSION_FAILED] = true;
    }
    writeGameSummaryReport("./out/game_summary.txt", score, energy, time, objectives, victory);
    cout << (victory ? "MISSION COMPLETE!" : "MISSION FAILED.") << endl;
}
                    
                   