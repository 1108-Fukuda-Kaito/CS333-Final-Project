#include <cassert>
#include <iostream>
#include "board.h"
#include "helpers.h"

using namespace std;

// Integration test 1: player collects a treasure
// classes: Player, Treasure, Board
void testPlayerCollectsTreasure() {
    Board* board = new Board();
    for (int i = 0; i < board->getTreasureNum(); i++) {
        board->getTreasureList()[i] = new Treasure(4, 4, false);
    }
    for (int i = 0; i < board->getTrapNum(); i++) {
        board->getTrapList()[i] = new Trap(4, 3, true, 20);
    }
    Player* player = board->getUser();
    player->setXCoord(2);
    player->setYCoord(2);
    board->getTreasureList()[0]->setXCoord(2);
    board->getTreasureList()[0]->setYCoord(2);
    checkLanded(board);
    assert(player->getCollectedTreasures() == 1);
    assert(board->getTreasureList()[0]->getClaimed() == true);
    delete board;
}

// Integration Test 2: player lands on a trap
// Classes: Player, Trap, Board
void testPlayerHitsTrap() {
    Board* board = new Board();
    // Initialize all treasures
    for (int i = 0; i < board->getTreasureNum(); i++) {
        board->getTreasureList()[i] = new Treasure(4, 4, false);
    }
    for (int i = 0; i < board->getTrapNum(); i++) {
        board->getTrapList()[i] = new Trap(4, 3, true, 20);
    }
    Player* player = board->getUser();
    player->setXCoord(2);
    player->setYCoord(2);
    board->getTrapList()[0]->setXCoord(2);
    board->getTrapList()[0]->setYCoord(2);
    checkLanded(board);
    assert(player->getHealth() == 80);
    assert(board->getTrapList()[0]->getInvis() == false);
    delete board;
}

// Integration test 3: player encounters opponent
// Classes: Player, Opponent, Board
void testPlayerEncountersOpponent() {
    Board* board = new Board();
    for (int i = 0; i < board->getTreasureNum(); i++) {
        board->getTreasureList()[i] = new Treasure(4, 4, false);
    }
    for (int i = 0; i < board->getTrapNum(); i++) {
        board->getTrapList()[i] = new Trap(4, 3, true, 20);
    }
    Player* player = board->getUser();
    Opponent* enemy = board->getEnemy();
    player->setXCoord(2);
    player->setYCoord(2);
    enemy->setXCoord(2);
    enemy->setYCoord(2);
    int originalHealth = player->getHealth();
    int damage = enemy->getDamage();
    checkLanded(board);
    assert(player->getHealth() == originalHealth - damage);
    delete board;
}

// Integration test 4: treasure stays claimed after the player leaves and returns
// Classes: Player, Treasure, Board
void testTreasureRemainsClaimed() {
    Board* board = new Board();
    for (int i = 0; i < board->getTreasureNum(); i++) {
        board->getTreasureList()[i] = new Treasure(4, 4, false);
    }
    for (int i = 0; i < board->getTrapNum(); i++) {
        board->getTrapList()[i] = new Trap(4, 3, true, 20);
    }
    Player* player = board->getUser();
    player->setXCoord(2);
    player->setYCoord(2);
    board->getTreasureList()[0]->setXCoord(2);
    board->getTreasureList()[0]->setYCoord(2);
    checkLanded(board);
    assert(player->getCollectedTreasures() == 1);
    assert(board->getTreasureList()[0]->getClaimed() == true);
    player->setXCoord(3);
    player->setYCoord(3);
    checkLanded(board);
    player->setXCoord(2);
    player->setYCoord(2);
    checkLanded(board);
    assert(player->getCollectedTreasures() == 1);
    assert(board->getTreasureList()[0]->getClaimed() == true);

    delete board;
}

// Integration test 5: player movement updates position on the board
// Classes: Player, Board
void testPlayerMovement() {
    Board* board = new Board();
    Player* player = board->getUser();
    player->setXCoord(2);
    player->setYCoord(2);
    assert(player->move('w', 5, 5) == true);
    assert(player->getYCoord() == 1);
    assert(player->move('d', 5, 5) == true);
    assert(player->getXCoord() == 3);
    assert(player->move('s', 5, 5) == true);
    assert(player->getYCoord() == 2);
    assert(player->move('a', 5, 5) == true);
    assert(player->getXCoord() == 2);
    delete board;
}

int main() {
    cout << "Running test 1" << endl;
    testPlayerCollectsTreasure();

    cout << "Running test 2" << endl;
    testPlayerHitsTrap();

    cout << "Running test 3" << endl;
    testPlayerEncountersOpponent();

    cout << "Running test 4" << endl;
    testTreasureRemainsClaimed();

    cout << "Running test 5" << endl;
    testPlayerMovement();

    cout << "All 5 integration tests passed!" << endl;
    return 0;
}

