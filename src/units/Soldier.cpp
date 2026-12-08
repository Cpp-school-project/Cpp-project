// Soldier.cpp
#include "Soldier.h"

Soldier::Soldier(int x, int y, int owner)
    : Unit(x, y, owner, Kasty::Soldier, 80, 15, 10, 2) {}