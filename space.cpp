#include "space.h"

Space::Space(){
    xCoord = -1;
    yCoord = -1;
}
Space::Space(int x, int y){
    xCoord = x;
    yCoord = y;
}
Space::Space(const Space& rhs){
    xCoord = rhs.xCoord;
    yCoord = rhs.yCoord;
}
int Space::getXCoord(){
    return xCoord;
}
void Space::setXCoord(int x){
    xCoord = x;
}
int Space::getYCoord(){
    return yCoord;
}
void Space::setYCoord(int y){
    yCoord = y;
}
void Space::randomCoords(int maxXNum, int maxYNum){
    int randomXCoord;
    int randomYCoord;
    do{
        randomXCoord = (rand() % maxXNum);
        randomYCoord = (rand() % maxYNum);
    }while(randomXCoord==0 && randomYCoord==0);
    xCoord = randomXCoord;
    yCoord = randomYCoord;
}
ostream& operator<<(ostream& out, const Space* s){
    out<<"Space: ("<<s->xCoord<<", "<<s->yCoord<<")"<<endl;
    return out;
}