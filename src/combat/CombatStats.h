//
// Created by strih on 09.12.2026.
//

#ifndef ANTWAR_COMBATSTATS_H
#define ANTWAR_COMBATSTATS_H


class CombatStats {
public:
    virtual ~CombatStats() = default;

    virtual int getAttack() const = 0;
    virtual int getDefense() const = 0;
    virtual int getAttackRange() const = 0;
};

#endif //ANTWAR_COMBATSTATS_H