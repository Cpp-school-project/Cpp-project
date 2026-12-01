// WingedAnt.cpp
#include "WingedAnt.h"

WingedAnt::WingedAnt(int x, int y, int owner)
    : Unit(x, y, owner, Kasty::WingedAnt, 50, 12, 5, 4) {}

bool WingedAnt::canCrossWater() const {
    return true;
}