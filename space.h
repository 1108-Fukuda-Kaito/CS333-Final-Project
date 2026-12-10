#ifndef SPACE_H
#define SPACE_H
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
//The space class. This is the abstract base class for treasures, traps, the player, and the opponent. It has properties that represent the coordinate

class Space{
    protected:
        int xCoord;
        int yCoord;

    public:
        Space();
        Space(int, int);
        Space(const Space&);

        virtual ~Space()=default;

        int getXCoord();
        void setXCoord(int);
        int getYCoord();
        void setYCoord(int);

        void randomCoords(int, int);
        friend ostream& operator<<(ostream&, const Space*);
        //pure virtual function below
        virtual char displaySpace(bool) = 0;
};

#endif