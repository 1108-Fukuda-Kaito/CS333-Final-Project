#ifndef TREASURE_H
#define TREASURE_H
#include "space.h"
//The treasure class. It has a property that tells us whether the treasure has already been claimed or not
class Treasure: public Space{
    bool claimed;
    public:
        Treasure();
        Treasure(int, int, bool);
        Treasure(const Treasure&);

        bool getClaimed();
        void setClaimed(bool);

        friend ostream& operator<<(ostream&, const Treasure*);
        char displaySpace(bool showTrue) override;
};
#endif