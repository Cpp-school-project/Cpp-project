//
// Created by strih on 09.12.2026.
//

#ifndef ANTWAR_COMBATRESOLVER_H
#define ANTWAR_COMBATRESOLVER_H


#include "CombatStats.h"
#include "units/Unit.h"
#include "colony/Chamber.h"
#include "map/GameMap.h"

class CombatResolver {
public:
    static bool canAttack(const Unit& attacker,
                          const CombatStats& attackerStats,
                          int targetX,
                          int targetY,
                          const GameMap& map);

    static bool attackUnit(Unit& attacker,
                           const CombatStats& attackerStats,
                           Unit& defender,
                           const CombatStats& defenderStats,
                           const GameMap& map);

    static bool attackChamber(Unit& attacker,
                              const CombatStats& attackerStats,
                              Chamber& targetChamber,
                              const GameMap& map);
};

#endif //ANTWAR_COMBATRESOLVER_H