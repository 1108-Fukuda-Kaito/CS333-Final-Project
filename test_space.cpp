#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include "player.h"
using namespace std;

static void testGetXCoord() {
    Player player(2, 3, 100, 0);
    assert(player.getXCoord() == 2);
}
static void testGetYCoord() {
    Player player(2, 3, 100, 0);
    assert(player.getYCoord() == 3);
}

static void testSpaceCopy() {
    Player player(2, 3, 100, 0);
    Player copied(player);
    assert(copied.getXCoord() == 2);
    assert(copied.getYCoord() == 3);
}

static void testSetXCoord() {
    Player player(2, 3, 100, 0);
    player.setXCoord(1);
    assert(player.getXCoord() == 1);
}
static void testSetYCoord() {
    Player player(2, 3, 100, 0);
    player.setYCoord(4);
    assert(player.getYCoord() == 4);
}

static void testSpaceOpOverload() {
    Player player(2, 3, 100, 0);
    ostringstream out;
    out << static_cast<Space*>(&player);
    assert(out.str() == "Space: (2, 3)\n");
}

static void testRandomCoords() {
    Player player(2, 3, 100, 0);
    srand(7);
    player.randomCoords(5, 5);
    assert(player.getXCoord() >= 0);
    assert(player.getXCoord() < 5);
    assert(player.getYCoord() >= 0);
    assert(player.getYCoord() < 5);
}
int main() {
    testGetXCoord();
    testGetYCoord();
    testSpaceCopy();
    testSetXCoord();
    testSetYCoord();
    testSpaceOpOverload();
    testRandomCoords();

    cout << "test_space.cpp passed" << endl;

    return 0;
}
