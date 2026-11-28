#include "logger.h"
#include "util.h"
#include<iostream>
#include<fstream>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, 
                            int remainingTime,
                    const bool objectives[NUM_OBJECTIVES],
                             bool victory)
                            {
                                ofstream out(filename);
                                if(!out){
                cout<<"Error opening file"<<filename<<endl;
                            return;
                            }
          out<<"GAME SUMMARY OF THE LAST TRAIN"<<endl;
                            if(victory)
                            out<<"VICTORY"<<endl;
                        else
                        out<<"DEFEAT"<<endl;
                            out<<"Final score:"<<score<<endl;
                out<<"Remaining energy:"<<remainingEnergy<<endl;
                 out<<"Remaining time:"<<remainingTime<<endl;
                            out<<"Objectives:"<<endl;
                     const char* names[NUM_OBJECTIVES]={
"Master key collected", "Clue digit 4 found",
 "Clue digit 2 found", "Clue digit 7 found",
 "Cabinet Unlocked", "Train Acquired", "Fuse Collected", 
 "Fuse Installed", "Lift Pass Collected",
 "Lift 2 Active", "Passenger Rescued",
 "Cat Carrier Collected", "Cat Secured", "Train Prepared", 
         "Mission Won", "Mission Failed"
                            };
                            for(int i=0; i<NUM_OBJECTIVES; i++) {
                                if(objectives[i])
                                out<<"[X] ";
                                else
                               out<<"[ ] ";
                            out<<names[i]<<endl;
                            }
                            out.close();
                        }
                        bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY],
                          int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                         {
                            ofstream out(filename);
                                if(!out){
                                return false;
                            }
                            out<<playerFloor<<" "<<playerRoom<<endl;
                            out<<energy<<" "<<time<<" "<<score<<endl;
                            out<<emergencyTripsLeft<<endl;
                            out<<inventoryCount<<endl;
                            for(int i=0; i<inventoryCount; i++){
                                out<<inventory[i]<<" ";
                            }
            
                            out<<endl;
                            for(int i=0; i<NUM_OBJECTIVES; i++){
                                if(objectives[i])
                                out<<1<<" ";
                            else out<<0<<" ";
                            }
                            out<<endl;
                            for(int f=0; f<NUM_FLOORS; f++){
                                for(int r=0; r<ROOMS_PER_FLOOR; r++){
                                    out<<entityCounts[f][r]<<" ";
                                    for(int k=0; k<entityCounts[f][r]; k++){
                                        out<<roomEntities[f][r][k]<<" ";
                                    }
                                    out<<endl;
                                }
                            }
                            out.close();
                            return true;
                         }
                         bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                        {
                            ifstream in(filename);
                            if(!in){
                                return false;
                            }
                            in>>playerFloor>>playerRoom;
                            in>>energy>>time>>score;
                            in>>emergencyTripsLeft;
                            in>>inventoryCount;
                            if(inventoryCount<0||inventoryCount>MAX_INVENTORY_CAPACITY){
                                return false;
                            }
                            for(int i=0; i<inventoryCount; i++){
                                in>>inventory[i];
                            }
                            for(int i=0; i<NUM_OBJECTIVES; i++){
                                int value;
                                in>>value;
                                if(value==1)
                                objectives[i]=true;
                            else
                            objectives[i]=false;
                            }
                             for(int f=0; f<NUM_FLOORS; f++){
                                for(int r=0; r<ROOMS_PER_FLOOR; r++){
                                    in>>entityCounts[f][r];
                                if(entityCounts[f][r]<0||entityCounts[f][r]>MAX_ENTITIES_PER_ROOM){
                                    return false;
                                   
                                    }
                                    for(int k=0; k<entityCounts[f][r]; k++){
                                        in>>roomEntities[f][r][k];
                                }

                                }
                             }
                            in.close();
                            return true;
                        }
