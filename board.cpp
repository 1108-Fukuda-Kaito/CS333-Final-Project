#include "board.h"

Board::Board(){
    gridWidth = 5;
    gridHeight = 5;
    grid = new char*[gridHeight];
    for(int i=0; i<gridHeight; i++){
        grid[i] = new char[gridWidth];
    }
    for(int i=0; i<gridHeight; i++){
        for(int j=0; j<gridWidth; j++){
            grid[i][j] = '.';
        }
    }
    trapNum = 6;
    trapList = new Trap*[trapNum]{};
    treasureNum = 5;
    treasureList = new Treasure*[treasureNum]{};
    user = new Player();
    enemy = new Opponent();
}
Board::Board(char** gArray, int width, int height, Trap** trapArray, int trapCount, Treasure** treasureArray, int treasureCount, Player* p, Opponent* o){
    gridWidth = width;
    gridHeight = height;
    grid = new char*[gridHeight];
    for(int i=0; i<gridHeight; i++){
        grid[i] = new char[gridWidth];
    }
    for(int i=0; i<gridHeight; i++){
        for(int j=0; j<gridWidth; j++){
            grid[i][j] = gArray[i][j];
        }
    }
    trapNum = trapCount;
    trapList = new Trap*[trapNum];
    for(int i=0; i<trapNum; i++){
        trapList[i] = trapArray[i];
    }
    treasureNum = treasureCount;
    treasureList = new Treasure*[treasureNum];
    for(int i=0; i<treasureNum; i++){
        treasureList[i] = treasureArray[i];
    }
    user = p;
    enemy = o;
}
Board::Board(const Board& rhs){
    gridWidth = rhs.gridWidth;
    gridHeight = rhs.gridHeight;
    grid = new char*[gridHeight];
    for(int i=0; i<gridHeight; i++){
        grid[i] = new char[gridWidth];
    }
    for(int i=0; i<gridHeight; i++){
        for(int j=0; j<gridWidth; j++){
            grid[i][j] = rhs.grid[i][j];
        }
    }
    trapNum = rhs.trapNum;
    trapList = new Trap*[trapNum]{};
    for(int i=0; i<trapNum; i++){
        if(rhs.trapList[i] != nullptr){
            trapList[i] = new Trap(*rhs.trapList[i]);
        }
    }
    treasureNum = rhs.treasureNum;
    treasureList = new Treasure*[treasureNum]{};
    for(int i=0; i<treasureNum; i++){
        if(rhs.treasureList[i] != nullptr){
            treasureList[i] = new Treasure(*rhs.treasureList[i]);
        }
    }
    user = new Player(*rhs.user);
    enemy = new Opponent(*rhs.enemy);
}

Trap** Board::getTrapList(){
    return trapList;
}
int Board::getTrapNum(){
    return trapNum;
}
Treasure** Board::getTreasureList(){
    return treasureList;
}
int Board::getTreasureNum(){
    return treasureNum;
}
Player* Board::getUser(){
    return user;
}
void Board::setUser(Player* u){
    user = u;
}
char** Board::getGrid(){
    return grid;
}
void Board::setGrid(char** g){
    grid = g;
}
int Board::getGridHeight(){
    return gridHeight;
}
void Board::setGridHeight(int gHeight){
    gridHeight = gHeight;
}
int Board::getGridWidth(){
    return gridWidth;
}
void Board::setGridWidth(int gWidth){
    gridWidth = gWidth;
}
Opponent* Board::getEnemy(){
    return enemy;
}
void Board::setEnemy(Opponent* e){
    enemy = e;
}


ostream& operator<<(ostream& out, const Board* b){
    for(int i=0; i<b->treasureNum; i++){
        Treasure* treasures = b->treasureList[i];
        b->grid[treasures->getYCoord()][treasures->getXCoord()] = treasures->displaySpace(false);
    }
    for(int i=0; i<b->trapNum; i++){
        Trap* traps = b->trapList[i];
        b->grid[traps->getYCoord()][traps->getXCoord()] = traps->displaySpace(false);
    }
    Player* u = b->user;
    b->grid[u->getYCoord()][u->getXCoord()] = u->displaySpace(true);
    Opponent* o = b->enemy;
    b->grid[o->getYCoord()][o->getXCoord()] = o->displaySpace(false);
    for(int i=0; i<b->gridHeight; i++){
        for(int j=0; j<b->gridWidth; j++){
            out<<"( "<<b->grid[i][j]<<" )";
        }
        out<<endl;
    }
    return out;
}

Board& Board::operator=(const Board& rhs){
    if(this == &rhs){
        return *this;
    }
    Board temp(rhs);
    // Swap grid
    char** tempGrid = grid;
    grid = temp.grid;
    temp.grid = tempGrid;
    // Swap dimensions
    int tempWidth = gridWidth;
    gridWidth = temp.gridWidth;
    temp.gridWidth = tempWidth;
    int tempHeight = gridHeight;
    gridHeight = temp.gridHeight;
    temp.gridHeight = tempHeight;
    // Swap traps
    Trap** tempTraps = trapList;
    trapList = temp.trapList;
    temp.trapList = tempTraps;
    int tempTrapNum = trapNum;
    trapNum = temp.trapNum;
    temp.trapNum = tempTrapNum;
    // Swap treasures
    Treasure** tempTreasures = treasureList;
    treasureList = temp.treasureList;
    temp.treasureList = tempTreasures;
    int tempTreasureNum = treasureNum;
    treasureNum = temp.treasureNum;
    temp.treasureNum = tempTreasureNum;
    // Swap player and opponent
    Player* tempUser = user;
    user = temp.user;
    temp.user = tempUser;
    Opponent* tempEnemy = enemy;
    enemy = temp.enemy;
    temp.enemy = tempEnemy;
    return *this;
}
Board::~Board(){
    for(int i=0; i<gridHeight; i++){
        delete [] grid[i];
    }
    delete[] grid;
    for(int i=0; i<treasureNum; i++){
        delete treasureList[i];
    }
    delete[] treasureList;
    for(int i=0; i<trapNum; i++){
        delete trapList[i];
    }
    delete[] trapList;
    delete user;
    delete enemy;
}
