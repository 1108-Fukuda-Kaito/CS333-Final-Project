#ifndef HELPERS_H
#define HELPERS_H
#include "board.h"
#include "space.h"
#include "trap.h"
#include "treasure.h"
#include "player.h"
#include "opponent.h"
//Asks the user for a direction and returns the letter
char askForDirection();

//Makes sure that there aren't two or more elements with the same coordinates. If there are, it will change the coordinates of that element
void checkDupes(Board*);

//Checks what space the player landed on and makes changes to the health or treasure stat depending on the space
void checkLanded(Board*);

//Makes sure that treasures aren't completely surrounded by traps
bool checkFairness(Board*);

//Makes all of the traps invisible
void allTrapsInvisible(Trap**, int);
#endif