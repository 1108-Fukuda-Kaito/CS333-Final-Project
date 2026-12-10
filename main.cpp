//Kaito Fukuda Adding comment for test Add Another Comment
#include "board.h"
#include "space.h"
#include "trap.h"
#include "treasure.h"
#include "helpers.h"
#include "player.h"
#include "opponent.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
#define WIDTH 5
#define HEIGHT 5

int main(){
    srand(time(0));
    char input;
    char playAgain = 'N';
    //The loop for each new game
    do{
        Board* game;
        Player* p;
        Opponent* o;
        //Keeps looping until the board is fair (no treasures surrounded completely by traps) and has no dupes
        do{
            game = new Board();
            p = game->getUser();
            o = game->getEnemy();
            game->makeElements<Treasure**, Treasure>(game->getTreasureList(), game->getTreasureNum(), WIDTH, HEIGHT);
            game->makeElements<Trap**, Trap>(game->getTrapList(), game->getTrapNum(), WIDTH, HEIGHT);
            o->randomCoords(WIDTH, HEIGHT);
            checkDupes(game);
            p->setXCoord(0);
            p->setYCoord(0);
            if(!checkFairness(game)){
                delete game;
                game = nullptr;
            }
        }while(game == nullptr);
        allTrapsInvisible(game->getTrapList(), game->getTrapNum());
        //Loop for during the game
        do{
            cout<<p;
            cout<<game;
            bool b;
            //Loops until valid input
            do{
                input = askForDirection();
                int playerX = p->getXCoord();
                int playerY = p->getYCoord();
                int enemyX = o->getXCoord();
                int enemyY = o->getYCoord();
                b = p->move(input, WIDTH, HEIGHT);
                checkLanded(game);
                o->randomCoords(WIDTH, HEIGHT);
                checkDupes(game);
                game->getGrid()[playerY][playerX]='.';
                game->getGrid()[enemyY][enemyX] = '.';
                cout<<endl<<endl;
            }while(!b);
            if(input=='q'){
                break;
            }
            if(p->getCollectedTreasures()==3 || p->getHealth()<=0){
                break;
            }

        }while(p->getCollectedTreasures()!=3 || p->getHealth()>0);
        cout<<p;
        cout<<game;
        if(p->getCollectedTreasures()==3){
            cout<<"Congratulations"<<endl;
        }
        if(p->getHealth()<=0){
            cout<<"Game Over"<<endl;
        }
        cout<<"Thanks for playing! Play again? (Y/N): ";
        cin>>playAgain;
        delete game;
    }while(playAgain != 'N');
}