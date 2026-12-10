#ifndef BOARD_H
#define BOARD_H
#include "space.h"
#include "trap.h"
#include "treasure.h"
#include "player.h"
#include "opponent.h"

//This keeps track of all of the elements of a board/grid (traps, treasures, the player, the opponent)

class Board{
    char** grid;
    int gridWidth;
    int gridHeight;
    Trap** trapList;
    int trapNum;
    Treasure** treasureList;
    int treasureNum;
    Player* user;
    Opponent* enemy;
    public: 
        Board();
        Board(char**, int, int, Trap**, int, Treasure**, int, Player*, Opponent*);
        Board(const Board&);

        Trap** getTrapList();
        int getTrapNum();

        Treasure** getTreasureList();
        int getTreasureNum();

        Player* getUser();
        void setUser(Player*);

        char** getGrid();
        void setGrid(char**);

        int getGridHeight();
        void setGridHeight(int);
        int getGridWidth();
        void setGridWidth(int);

        Opponent* getEnemy();
        void setEnemy(Opponent*);
        //Template function that  fills a list with new treasures or traps with random coordinates
        template <typename T1, typename T2>
        void makeElements(T1 list, int num, int maxX, int maxY){
            for(int i=0; i<num; i++){
                list[i] = new T2();
                list[i]->randomCoords(maxX, maxY);
            }
        }
        friend ostream& operator<<(ostream&, const Board*);
        Board& operator=(const Board&);
        ~Board();

};

#endif

