#include "player.h"
Player::Player():Space(){
    health = 100;
    collectedTreasures = 0;
}
Player::Player(int x, int y, int h, int c):Space(x,y){
    health = h;
    collectedTreasures = c;
}
Player::Player(const Player& rhs):Space(rhs){
    health = rhs.health;
    collectedTreasures = rhs.collectedTreasures;
}
int Player::getHealth(){
    return health;
}
int Player::getCollectedTreasures(){
    return collectedTreasures;
}

bool Player::move(char c, int xMax, int yMax){
    switch(c){
        case 'w':
            if(yCoord==0){
                cout<<"Invalid movement"<<endl;
                return false;
            }
            yCoord--;
            return true;
        case 'a':
            if(xCoord==0){
                cout<<"Invalid movement"<<endl;
                return false;
            }
            xCoord--;
            return true;
        case 's':
            if(yCoord==yMax-1){
                cout<<"Invalid movement"<<endl;
                return false;
            }
            yCoord++;
            return true;
        case 'd':
            if(xCoord==xMax-1){
                cout<<"Invalid movement"<<endl;
                return false;
            }
            xCoord++;
            return true;
        case 'q':
            return true;
    }
    cout<<"Invalid movement"<<endl;
    return false;

}
void Player::addTreasure(){
    collectedTreasures = collectedTreasures+1;
}

char Player::displaySpace(bool){
    return 'P';
}

ostream& operator<<(ostream& out, const Player* p){
    out<<"Health:  "<<p->health<<"  |  Treasures:  "<<p->collectedTreasures<<endl;
    return out;
}
//Operator overload
void Player::operator-(int dmg){
    health=health-dmg;
}
