#include "UnitFactory.h"
#include "Worker.h"
#include "Soldier.h"
#include "Shooter.h"
#include "WingedAnt.h"
#include "Beetle.h"
#include <stdexcept>

std::unique_ptr<Unit> UnitFactory::createUnit(Kasty kasta, int x, int y, int owner) {
    switch (kasta) {
        case Kasty::Worker:
            return std::make_unique<Worker>(x, y, owner);
        case Kasty::Soldier:
            return std::make_unique<Soldier>(x, y, owner);
        case Kasty::Shooter:
            return std::make_unique<Shooter>(x, y, owner);
        case Kasty::WingedAnt:
            return std::make_unique<WingedAnt>(x, y, owner);
        case Kasty::Beetle:
            return std::make_unique<Beetle>(x, y, owner);
        default:
            throw std::invalid_argument("Neznama kasta jednotky");
    }
}

int UnitFactory::getFoodCost(Kasty kasta) {
    switch (kasta) {
        case Kasty::Worker:    return 10;
        case Kasty::Soldier:   return 25;
        case Kasty::Shooter:   return 30;
        case Kasty::WingedAnt: return 35;
        case Kasty::Beetle:    return 50;
        default:               return 0;
    }
}