#include "opponent.h"
Opponent::Opponent():Space(){
    damage = 30;
}
Opponent::Opponent(int x, int y, int d):Space(x,y){
    damage=d;
}
Opponent::Opponent(const Opponent& rhs):Space(rhs){
    damage = rhs.damage;
}
int Opponent::getDamage(){
    return damage;
}
void Opponent::setDamage(int d){
    damage = d;
}
char Opponent::displaySpace(bool showTrue) {
    if(showTrue){
        return 'O';
    }
    return '.';
}
ostream& operator<<(ostream& out , const Opponent* o){
    out<<"O: ("<<o->xCoord<<", "<<o->yCoord<<") | Damage = "<<o->damage<<endl;
    return out;
}
