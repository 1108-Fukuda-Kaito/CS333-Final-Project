#include "trap.h"
Trap::Trap():Space(){
    invisible = false;
    damage = 20;
}
Trap::Trap(int x, int y, bool invis, int dmg):Space(x,y){
    invisible = invis;
    damage = dmg;
}
Trap::Trap(const Trap& rhs):Space(rhs){
    invisible = rhs.invisible;
    damage = rhs.damage;
}
bool Trap::getInvis(){
    return invisible;
}
void Trap::setInvisible(bool b){
    invisible = b;
}
int Trap::getDamage(){
    return damage;
}
char Trap::displaySpace(bool showTrue){
    if(!invisible || showTrue){
        return 'X';
    }
    return '.'; 
}
ostream& operator<<(ostream& out , const Trap* t){
    out<<"X: ("<<t->xCoord<<", "<<t->yCoord<<") | Damage = "<<t->damage<<" | Invisible: "<<t->invisible<<endl;
    return out;
}