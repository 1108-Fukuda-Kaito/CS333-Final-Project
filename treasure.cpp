#include "treasure.h"

Treasure::Treasure():Space(){
    claimed = false;
}
Treasure::Treasure(int x, int y, bool c):Space(x, y){
    claimed = c;
}
Treasure::Treasure(const Treasure& rhs):Space(rhs){
    claimed = rhs.claimed;
}
bool Treasure::getClaimed(){
    return claimed;
}
void Treasure::setClaimed(bool b){
    claimed = b;;
}
char Treasure::displaySpace(bool showTrue){
    if(showTrue){
        return 'T';
    }
    return '.';
}
ostream& operator<<(ostream& out, const Treasure* t){
    out<<"Treasure: ("<<t->xCoord<<", "<<t->yCoord<<") | Claimed = "<<t->claimed<<endl;
    return out;
}