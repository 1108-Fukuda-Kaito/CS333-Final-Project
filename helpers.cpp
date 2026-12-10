 #include "helpers.h"
char askForDirection(){
    char input;
    cout<<"Move (W/A/S/D) : ";
    cin>>input;
    return input;
}
//Checks the coordinates of the treasures, traps, and opponent
void checkDupes(Board* b){
    int currentX;
    int currentY;
    Player* p = b->getUser();
    Opponent* o = b->getEnemy();
    Treasure** treasureL = b->getTreasureList();
    Trap** trapL = b->getTrapList();
    int treasureSize = b->getTreasureNum();
    int trapSize = b->getTrapNum();
    int gridX = b->getGridWidth();
    int gridY = b->getGridHeight();
    for(int i=0; i<treasureSize-1; i++){
        currentX = treasureL[i]->getXCoord();
        currentY = treasureL[i]->getYCoord();
        //Prevents dupes within the treasure list
        for(int j=i+1; j<treasureSize;j++){
            if(currentX==treasureL[j]->getXCoord() && currentY==treasureL[j]->getYCoord()){
                treasureL[j]->randomCoords(gridX, gridY);
                i=0;
            }
        }
        for(int k=0; k<treasureSize; k++){
            currentX = treasureL[k]->getXCoord();
            currentY = treasureL[k]->getYCoord();
            //Prevents opponent overlapping with any treasures
            if(o->getXCoord()==treasureL[k]->getXCoord() && o->getYCoord()==treasureL[k]->getYCoord()){
                o->randomCoords(gridX, gridY);
                i=0;
            }
            //Prevents dupes between the trap list and the treasure list
            for(int z=0; z<trapSize; z++){
                if(currentX==trapL[z]->getXCoord() && currentY==trapL[z]->getYCoord()){
                    trapL[z]->randomCoords(gridX, gridY);
                    i=0;
                }
                //Prevents opponent overlapping with any traps
                if(o->getXCoord()==trapL[z]->getXCoord() && o->getYCoord()==trapL[z]->getYCoord()){
                    o->randomCoords(gridX, gridY);
                    i=0;
                }
            }
        }
        //Prevents dupes within the trap list
        for(int x=0; x<trapSize-1; x++){
            currentX = trapL[x]->getXCoord();
            currentY = trapL[x]->getYCoord();
            for(int w=x+1; w<trapSize; w++){
                if(currentX==trapL[w]->getXCoord() && currentY==trapL[w]->getYCoord()){
                    trapL[w]->randomCoords(gridX, gridY);
                    i=0;
                }
                //2nd check for any overlaps between the opponent and traps
                if(o->getXCoord()==trapL[w]->getXCoord() && o->getYCoord()==trapL[w]->getYCoord()){
                    o->randomCoords(gridX, gridY);
                    i=0;
                }
            }
        }
        //Prevents overlaps for the player and the opponent.
        if(p->getXCoord()==o->getXCoord() && p->getYCoord()==o->getYCoord()){
            o->randomCoords(gridX, gridY);
            i=0;
        }
    }
}
void checkLanded(Board* b){
    Player* p = b->getUser();
    int playerX = p->getXCoord();
    int playerY = p->getYCoord();
    Opponent* opp = b->getEnemy();
    Treasure** treasureList = b->getTreasureList();
    Trap** trapList = b->getTrapList();
    int treasureSize = b->getTreasureNum();
    int trapSize = b->getTrapNum();
    //Checks to see if the player landed on a treasure. If they did, they gain a treasure and the treasure will be claimed
    for(int i=0; i<treasureSize; i++){
        if(playerX==treasureList[i]->getXCoord() && playerY==treasureList[i]->getYCoord()){
            if(!treasureList[i]->getClaimed()){
                p->addTreasure();
                treasureList[i]->setClaimed(true);
            }
        }
    }
    //Checks to see if the player landed on a trap. If they did, they will lose health and the trap becomes visible
    for(int i=0; i<trapSize; i++){
        if(playerX==trapList[i]->getXCoord() && playerY==trapList[i]->getYCoord() && trapList[i]->getInvis()==true){
            *p-(trapList[i]->getDamage());
            trapList[i]->setInvisible(false);
        }
    }
    if(playerX==opp->getXCoord() && playerY==opp->getYCoord()){
        *p-(opp->getDamage());
    }
}
bool checkFairness(Board* b){
    char** grid = b->getGrid();
    int maxX = b->getGridWidth();
    int maxY = b->getGridHeight();
    Treasure** treasureList = b->getTreasureList();
    int treasureSize = b->getTreasureNum();
    for(int i=0; i<treasureSize; i++){
        int safeSpaces = 0;
        int treasureX = treasureList[i]->getXCoord();
        int treasureY = treasureList[i]->getYCoord();
        //This ensures that treasures aren't completely surrounded by traps. It also has checkers for treasures that are on the edge of the grid.
        //These checkers prevent segmentation faults.
        if(treasureX != 0){
            if(grid[treasureY][treasureX - 1] != 'X'){
                safeSpaces++;
            }
        }

        if(treasureX != maxX - 1){
            if(grid[treasureY][treasureX + 1] != 'X'){
                safeSpaces++;
            }
        }

        if(treasureY != 0){
            if(grid[treasureY - 1][treasureX] != 'X'){
                safeSpaces++;
            }
        }

        if(treasureY != maxY - 1){
            if(grid[treasureY + 1][treasureX] != 'X'){
                safeSpaces++;
            }
        }
        if(safeSpaces==0){
            return false;
        }
    }
    return true;

}
void allTrapsInvisible(Trap** list, int num){
    for(int i=0; i<num; i++){
        list[i]->setInvisible(true);
    }
}