#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include "player.h"
using namespace std;

static void testMoveUp() {
    Player player(2, 2, 100, 0);
    assert(player.move('w', 5, 5));
    assert(player.getYCoord() == 1);
}

static void testMoveLeft() {
    Player player(2, 2, 100, 0);
    assert(player.move('a', 5, 5));
    assert(player.getXCoord() == 1);
}

static void testMoveDown() {
    Player player(2, 2, 100, 0);
    assert(player.move('s', 5, 5));
    assert(player.getYCoord() == 3);
}

static void testMoveRight() {
    Player player(2, 2, 100, 0);
    assert(player.move('d', 5, 5));
    assert(player.getXCoord() == 3);
}


static void testInvalidMovement() {
    Player player(2, 2, 100, 0);
    assert(player.move('q', 5, 5));
}

static void testBoundaryMovement() {
    Player edge(0, 0, 100, 0);
    assert(!edge.move('w', 5, 5));
    assert(!edge.move('a', 5, 5));
    assert(edge.getXCoord() == 0);
    assert(edge.getYCoord() == 0);
    Player bottomRight(4, 4, 100, 0);
    assert(!bottomRight.move('s', 5, 5));
    assert(!bottomRight.move('d', 5, 5));
}

static void testPlayerCopy() {
    Player player(1, 1, 100, 0);
    Player copied(player);
    assert(copied.getHealth() == 100);
    assert(copied.getCollectedTreasures() == 0);
}

static void testAddTreasure() {
    Player player(1, 1, 100, 0);
    player.addTreasure();
    player.addTreasure();
    assert(player.getCollectedTreasures() == 2);
}

static void testMinusOverload() {
    Player player(1, 1, 100, 0);
    player - 25;
    assert(player.getHealth() == 75);
}

int main() {
    testMoveUp();
    testMoveLeft();
    testMoveDown();
    testMoveRight();
    testInvalidMovement();
    testBoundaryMovement();
    testPlayerCopy();
    testAddTreasure();
    testMinusOverload();
    cout << "test_player.cpp passed" << endl;
    return 0;
}
