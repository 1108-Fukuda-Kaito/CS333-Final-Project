#ifndef OPPONENT_H
#define OPPONENT_H
#include "space.h"
//The opponent class. It has a property that represents the damage it can deal to the player
class Opponent:public Space{
    int damage;
    public:
        Opponent();
        Opponent(int, int, int);
        Opponent(const Opponent&);

        int getDamage();
        void setDamage(int);

        char displaySpace(bool showTrue) override;
        friend ostream& operator<<(ostream&, const Opponent*);

};
#endif