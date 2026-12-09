//
// Created by strih on 09.12.2026.
//

#ifndef ANTWAR_BASECOMBATSTATS_H
#define ANTWAR_BASECOMBATSTATS_H


#include "CombatStats.h"
#include "units/Unit.h"

class BaseCombatStats : public CombatStats {
private:
    const Unit& m_unit;

public:
    explicit BaseCombatStats(const Unit& unit);

    int getAttack() const override;
    int getDefense() const override;
    int getAttackRange() const override;
};
#endif //ANTWAR_BASECOMBATSTATS_H