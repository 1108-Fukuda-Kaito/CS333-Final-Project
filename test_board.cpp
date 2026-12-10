#include <cassert>
#include <iostream>
#include <sstream>
#include "board.h"
using namespace std;

static Board* makeTestBoard() {
    Board* board = new Board();
    for (int i = 0; i < board->getTreasureNum(); i++) {
        board->getTreasureList()[i] = new Treasure(4, 4, false);
    }
    for (int i = 0; i < board->getTrapNum(); i++) {
        board->getTrapList()[i] = new Trap(4, 3, false, 20);
    }
    board->getUser()->setXCoord(0);
    board->getUser()->setYCoord(0);
    board->getEnemy()->setXCoord(4);
    board->getEnemy()->setYCoord(4);
    return board;
}

static void testGetTrapList() {
    Board* board = makeTestBoard();
    assert(board->getTrapList() != nullptr);
    assert(board->getTrapList()[0] != nullptr);
    assert(board->getTrapList()[0]->getDamage() == 20);
    delete board;
}

static void testGetTrapNum() {
    Board* board = makeTestBoard();
    assert(board->getTrapNum() == 6);
    delete board;
}

static void testGetTreasureList() {
    Board* board = makeTestBoard();
    assert(board->getTreasureList() != nullptr);
    assert(board->getTreasureList()[0] != nullptr);
    assert(board->getTreasureList()[0]->getClaimed() == false);
    delete board;
}

static void testGetTreasureNum() {
    Board* board = makeTestBoard();
    assert(board->getTreasureNum() == 5);
    delete board;
}

static void testGetUser() {
    Board* board = makeTestBoard();
    assert(board->getUser() != nullptr);
    assert(board->getUser()->getHealth()==100);
    delete board;
}

static void testSetUser() {
    Board* board = makeTestBoard();
    Player* oldUser = board->getUser();
    Player* newUser = new Player(2, 3, 80, 1);
    board->setUser(newUser);
    assert(board->getUser() == newUser);
    assert(board->getUser()->getXCoord() == 2);
    delete oldUser;
    delete board;
}

static void testGetEnemy() {
    Board* board = makeTestBoard();
    assert(board->getEnemy() != nullptr);
    assert(board->getEnemy()->getDamage()==30);
    delete board;
}

static void testSetEnemy() {
    Board* board = makeTestBoard();
    Opponent* oldEnemy = board->getEnemy();
    Opponent* newEnemy = new Opponent(2, 3, 15);
    board->setEnemy(newEnemy);
    assert(board->getEnemy() == newEnemy);
    assert(board->getEnemy()->getDamage() == 15);
    delete oldEnemy;
    delete board;
}

static void testGetGrid() {
    Board* board = makeTestBoard();
    assert(board->getGrid() != nullptr);
    assert(board->getGrid()[0][0] == '.');
    delete board;
}


static void testGetGridWidth() {
    Board* board = makeTestBoard();
    assert(board->getGridWidth() == 5);
    delete board;
}

static void testSetGridWidth() {
    Board* board = makeTestBoard();
    board->setGridWidth(4);
    assert(board->getGridWidth() == 4);
    board->setGridWidth(5);
    delete board;
}

static void testGetGridHeight() {
    Board* board = makeTestBoard();
    assert(board->getGridHeight() == 5);
    delete board;
}

static void testSetGridHeight() {
    Board* board = makeTestBoard();
    board->setGridHeight(4);
    assert(board->getGridHeight() == 4);
    board->setGridHeight(5);
    delete board;
}

static void testBoardOutput() {
    Board* board = makeTestBoard();
    ostringstream out;
    out << board;
    string expected =
        "( P )( . )( . )( . )( . )\n"
        "( . )( . )( . )( . )( . )\n"
        "( . )( . )( . )( . )( . )\n"
        "( . )( . )( . )( . )( X )\n"
        "( . )( . )( . )( . )( . )\n";
    assert(out.str() == expected);
    delete board;
}

static void testAssignmentOperator() {
    Board* original = makeTestBoard();
    Board* copied = makeTestBoard();

    *copied = *original;

    assert(copied->getGridWidth() == original->getGridWidth());
    assert(copied->getGridHeight() == original->getGridHeight());

    assert(copied->getUser() != original->getUser());
    assert(copied->getEnemy() != original->getEnemy());

    assert(copied->getTrapList()[0] != original->getTrapList()[0]);
    assert(copied->getTreasureList()[0] != original->getTreasureList()[0]);

    copied->getUser()->setXCoord(3);

    assert(original->getUser()->getXCoord() == 0);

    delete copied;
    delete original;
}

static void testSelfAssignment() {
    Board* board = makeTestBoard();
    Player* originalUser = board->getUser();
    *board = *board;
    assert(board->getUser() == originalUser);
    assert(board->getUser()->getXCoord() == 0);
    delete board;
}

static void testMakeTreasureElements() {
    Board* board = new Board();
    board->makeElements<Treasure**, Treasure>(
        board->getTreasureList(),
        board->getTreasureNum(),
        5,
        5
    );
    for (int i = 0; i < board->getTreasureNum(); i++) {
        assert(board->getTreasureList()[i] != nullptr);

        assert(board->getTreasureList()[i]->getXCoord() >= 0);
        assert(board->getTreasureList()[i]->getXCoord() < 5);

        assert(board->getTreasureList()[i]->getYCoord() >= 0);
        assert(board->getTreasureList()[i]->getYCoord() < 5);
    }

    delete board;
}

static void testMakeTrapElements() {
    Board* board = new Board();
    board->makeElements<Trap**, Trap>(
        board->getTrapList(),
        board->getTrapNum(),
        5,
        5
    );
    for (int i = 0; i < board->getTrapNum(); i++) {
        assert(board->getTrapList()[i] != nullptr);
        assert(board->getTrapList()[i]->getXCoord() >= 0);
        assert(board->getTrapList()[i]->getXCoord() < 5);
        assert(board->getTrapList()[i]->getYCoord() >= 0);
        assert(board->getTrapList()[i]->getYCoord() < 5);
    }
    delete board;
}

int main() {
    testGetTrapList();
    testGetTrapNum();
    testGetTreasureList();
    testGetTreasureNum();

    testGetUser();
    testSetUser();
    testGetEnemy();
    testSetEnemy();

    testGetGrid();
    testGetGridWidth();
    testSetGridWidth();
    testGetGridHeight();
    testSetGridHeight();

    testBoardOutput();

    testAssignmentOperator();
    testSelfAssignment();

    testMakeTreasureElements();
    testMakeTrapElements();

    cout << "test_board.cpp passed" << endl;

    return 0;
}
