#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include "trap.h"
using namespace std;
static void testTrapCopy() {
    Trap trap(1, 2, true, 30);
    Trap copied(trap);
    assert(copied.getXCoord() == 1);
    assert(copied.getYCoord() == 2);
    assert(copied.getInvis());
    assert(copied.getDamage() == 30);
}

static void testGetInvis() {
    Trap trap(1, 2, true, 30);
    assert(trap.getInvis());
}

static void testGetDamage() {
    Trap trap(1, 2, true, 30);
    assert(trap.getDamage() == 30);
}

static void testSetInvisible() {
    Trap trap(1, 2, true, 30);
    trap.setInvisible(false);
    assert(!trap.getInvis());
    trap.setInvisible(true);
    assert(trap.getInvis());
}

static void testTrapDisplaySpace() {
    Trap trap(1, 2, true, 30);
    assert(trap.displaySpace(false) == '.');
    assert(trap.displaySpace(true) == 'X');
    trap.setInvisible(false);
    assert(trap.displaySpace(false) == 'X');
}

static void testTrapOpOverload() {
    Trap trap(1, 2, true, 30);
    ostringstream out;
    out << &trap;
    assert(out.str() == "X: (1, 2) | Damage = 30 | Invisible: 1\n");}

int main() {
    testTrapCopy();
    testGetInvis();
    testGetDamage();
    testSetInvisible();
    testTrapDisplaySpace();
    testTrapOpOverload();
    cout << "test_trap.cpp passed" << endl;
    return 0;
}
