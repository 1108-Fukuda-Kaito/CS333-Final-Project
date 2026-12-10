#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include "treasure.h"
using namespace std;

static void testTreasureCopy() {
    Treasure treasure(2, 1, false);
    Treasure copied(treasure);
    assert(copied.getXCoord() == 2);
    assert(copied.getYCoord() == 1);
    assert(!copied.getClaimed());
}

static void testGetClaimed() {
    Treasure treasure(2, 1, false);
    assert(!treasure.getClaimed());
}

static void testSetClaimed() {
    Treasure treasure(2, 1, false);
    treasure.setClaimed(true);
    assert(treasure.getClaimed());
    treasure.setClaimed(false);
    assert(!treasure.getClaimed());
}

static void testDisplaySpace() {
    Treasure treasure(2, 1, false);
    assert(treasure.displaySpace(false) == '.');
    assert(treasure.displaySpace(true) == 'T');
}

static void testTreasureOpOverload() {
    Treasure treasure(2, 1, false);
    treasure.setClaimed(true);
    ostringstream out;
    out << &treasure;
    assert(out.str() == "Treasure: (2, 1) | Claimed = 1\n");
}

int main() {
    testTreasureCopy();
    testGetClaimed();
    testSetClaimed();
    testDisplaySpace();
    testTreasureOpOverload();
    cout << "test_treasure.cpp passed" << endl;

    return 0;
}