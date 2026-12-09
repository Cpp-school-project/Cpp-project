#include "BaseCombatStats.h"

BaseCombatStats::BaseCombatStats(const Unit& unit)
    : m_unit(unit) {}

int BaseCombatStats::getAttack() const {
    return m_unit.getAttack();
}

int BaseCombatStats::getDefense() const {
    return m_unit.getDefense();
}

int BaseCombatStats::getAttackRange() const {
    return m_unit.getAttackRange();
}