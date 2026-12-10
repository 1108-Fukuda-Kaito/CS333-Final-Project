#ifndef TRAP_H
#define TRAP_H
#include "space.h"
//The trap class. It has a property that shows how much damage it can deal to the player and a property that determines whether the trap is visible
//or not.
class Trap: public Space{
    bool invisible;
    int damage;
    public:
        Trap();
        Trap(int, int, bool, int);
        Trap(const Trap&);

        bool getInvis();
        void setInvisible(bool);
        int getDamage();
        void setDamage(int);
        friend ostream& operator<<(ostream&, const Trap*);
        char displaySpace(bool showTrue) override;
};
#endif