#include "CombatResolver.h"
#include <algorithm>
#include <cmath>

bool CombatResolver::canAttack(const Unit& attacker,
                               const CombatStats& attackerStats,
                               int targetX,
                               int targetY,
                               const GameMap& map) {
    if (!attacker.isAlive() || attacker.hasAttacked() || !map.isValidPosition(targetX, targetY)) {
        return false;
    }
    int distance = std::abs(targetX - attacker.getX()) + std::abs(targetY - attacker.getY());
    return distance > 0 && distance <= attackerStats.getAttackRange();
}

bool CombatResolver::attackUnit(Unit& attacker,
                                const CombatStats& attackerStats,
                                Unit& defender,
                                const CombatStats& defenderStats,
                                const GameMap& map) {
    if (!defender.isAlive() || attacker.getOwner() == defender.getOwner()) {
        return false;
    }
    if (!canAttack(attacker, attackerStats, defender.getX(), defender.getY(), map)) {
        return false;
    }

    int damage = std::max(1, attackerStats.getAttack() - defenderStats.getDefense() / 2);
    defender.takeDamage(damage);
    attacker.setAttacked(true);
    return true;
}

bool CombatResolver::attackChamber(Unit& attacker,
                                   const CombatStats& attackerStats,
                                   Chamber& targetChamber,
                                   const GameMap& map) {
    if (!targetChamber.isAlive() || attacker.getOwner() == targetChamber.getOwner()) {
        return false;
    }
    if (!canAttack(attacker, attackerStats, targetChamber.getX(), targetChamber.getY(), map)) {
        return false;
    }

    targetChamber.takeDamage(std::max(1, attackerStats.getAttack()));
    attacker.setAttacked(true);
    return true;
}