#include <cassert>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include "opponent.h"
using namespace std;

static void testOpponentCopy() {
    Opponent opponent(3, 2, 40);
    Opponent copied(opponent);
    assert(copied.getXCoord() == 3);
    assert(copied.getYCoord() == 2);
    assert(copied.getDamage() == 40);
}

static void testGetDamage() {
    Opponent opponent(3, 2, 40);
    assert(opponent.getDamage() == 40);
}

static void testSetDamage() {
    Opponent opponent(3, 2, 40);
    opponent.setDamage(15);
    assert(opponent.getDamage() == 15);
}

static void testOpponentDisplaySpace() {
    Opponent opponent(3, 2, 40);
    assert(opponent.displaySpace(false) == '.');
    assert(opponent.displaySpace(true) == 'O');
}

static void testOpponentOpOverload() {
    Opponent opponent(3, 2, 40);
    opponent.setDamage(15);
    ostringstream out;
    out << &opponent;
    assert(out.str() == "O: (3, 2) | Damage = 15\n");
}

int main() {
    testOpponentCopy();
    testGetDamage();
    testSetDamage();
    testOpponentDisplaySpace();
    testOpponentOpOverload();
    cout << "test_opponent.cpp passed" << endl;
    return 0;
}