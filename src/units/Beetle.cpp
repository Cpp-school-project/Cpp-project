#include "Beetle.h"

Beetle::Beetle(int x, int y, int owner)
    : Unit(x, y, owner, Kasty::Beetle, 150, 25, 25, 1, 1) {}

bool Beetle::canCrossWater() const {
    return true;
}