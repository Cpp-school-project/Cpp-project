#include "Colony.h"
#include "units/UnitFactory.h"
#include <algorithm>

Colony::Colony(int owner, int initialFood)
    : m_owner(owner), m_food(initialFood) {}

int Colony::getOwner() const { return m_owner; }
int Colony::getFood() const { return m_food; }
const std::vector<std::unique_ptr<Unit>>& Colony::getUnits() const { return m_units; }
const std::vector<std::unique_ptr<Chamber>>& Colony::getChambers() const { return m_chambers; }

Unit* Colony::getUnitAt(int x, int y) {
    for (const auto& unit : m_units) {
        if (unit->isAlive() && unit->getX() == x && unit->getY() == y) {
            return unit.get();
        }
    }
    return nullptr;
}

void Colony::addFood(int amount) {
    if (amount > 0) {
        m_food += amount;
    }
}

bool Colony::spendFood(int amount) {
    if (amount < 0 || m_food < amount) {
        return false;
    }
    m_food -= amount;
    return true;
}

bool Colony::hasChamber(ChamberType type) const {
    for (const auto& chamber : m_chambers) {
        if (chamber && chamber->isAlive() && chamber->getType() == type) {
            return true;
        }
    }
    return false;
}

bool Colony::canBuildChamber(ChamberType type) const {
    if (m_food < Chamber::getBuildCost(type)) {
        return false;
    }
    switch (type) {
        case ChamberType::QueenChamber:
            return !hasChamber(ChamberType::QueenChamber);
        case ChamberType::Hatchery:
        case ChamberType::Pantry:
            return hasChamber(ChamberType::QueenChamber);
        case ChamberType::Barracks:
            return hasChamber(ChamberType::Hatchery) && hasChamber(ChamberType::Pantry);
        case ChamberType::AcidLab:
            return hasChamber(ChamberType::Barracks);
        default:
            return false;
    }
}

bool Colony::buildChamber(ChamberType type, int x, int y) {
    if (!canBuildChamber(type)) {
        return false;
    }
    spendFood(Chamber::getBuildCost(type));
    m_chambers.push_back(std::make_unique<Chamber>(x, y, m_owner, type));
    return true;
}

bool Colony::canSpawnUnit(Kasty kasta) const {
    if (m_food < UnitFactory::getFoodCost(kasta)) {
        return false;
    }
    switch (kasta) {
        case Kasty::Worker:
            return hasChamber(ChamberType::Hatchery);
        case Kasty::Soldier:
        case Kasty::WingedAnt:
        case Kasty::Beetle:
            return hasChamber(ChamberType::Barracks);
        case Kasty::Shooter:
            return hasChamber(ChamberType::AcidLab);
        default:
            return false;
    }
}

bool Colony::spawnUnit(Kasty kasta, int x, int y) {
    if (!canSpawnUnit(kasta)) {
        return false;
    }
    spendFood(UnitFactory::getFoodCost(kasta));
    m_units.push_back(UnitFactory::createUnit(kasta, x, y, m_owner));
    return true;
}

void Colony::addUnit(std::unique_ptr<Unit> unit) {
    if (unit) {
        m_units.push_back(std::move(unit));
    }
}

void Colony::cleanupDestroyed() {
    m_units.erase(
        std::remove_if(m_units.begin(), m_units.end(),
                       [](const std::unique_ptr<Unit>& u) { return !u || !u->isAlive(); }),
        m_units.end()
    );
    m_chambers.erase(
        std::remove_if(m_chambers.begin(), m_chambers.end(),
                       [](const std::unique_ptr<Chamber>& c) { return !c || !c->isAlive(); }),
        m_chambers.end()
    );
}

bool Colony::isDefeated() const {
    return m_units.empty() && m_chambers.empty();
}

void Colony::resetUnitsTurn() {
    for (const auto& unit : m_units) {
        if (unit && unit->isAlive()) {
            unit->resetTurn();
        }
    }
}