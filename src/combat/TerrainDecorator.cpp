#include "TerrainDecorator.h"
#include <algorithm>

TerrainDecorator::TerrainDecorator(std::unique_ptr<CombatStats> wrapped, TerrainType terrain)
    : CombatDecorator(std::move(wrapped)), m_terrain(terrain) {}

int TerrainDecorator::getAttack() const {
    int base = m_wrapped->getAttack();
    switch (m_terrain) {
    case TerrainType::Stone:
        return base + 1;
    default:
        return base;
    }
}

int TerrainDecorator::getDefense() const {
    int base = m_wrapped->getDefense();
    switch (m_terrain) {
    case TerrainType::Leaf:
        return base + 2;
    case TerrainType::Stone:
        return base + 1;
    case TerrainType::Sand:
        return std::max(0, base - 1);
    default:
        return base;
    }
}

int TerrainDecorator::getAttackRange() const {
    return m_wrapped->getAttackRange();
}