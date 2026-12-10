#ifndef PLAYER_H
#define PLAYER_H
#include "space.h"
//The player class. It has properties that represent the player health and the number of treasures the player has found
class Player: public Space{
    int health;
    int collectedTreasures;
    public:
        Player();
        Player(int, int, int, int);
        Player(const Player&);
        
        int getHealth();
        int getCollectedTreasures();
        void addTreasure();
        bool move(char, int, int);

        char displaySpace(bool showTrue) override;
        //Operator overload for requirement. This subtracts health from the user
        void operator-(int);
        friend ostream& operator<<(ostream&, const Player*);
};
#endif