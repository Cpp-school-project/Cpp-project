//
// Created by strih on 09.12.2026.
//

#ifndef ANTWAR_COMBATDECORATOR_H
#define ANTWAR_COMBATDECORATOR_H

#include "CombatStats.h"
#include <memory>
#include <utility>

class CombatDecorator : public CombatStats {
protected:
    std::unique_ptr<CombatStats> m_wrapped;

public:
    explicit CombatDecorator(std::unique_ptr<CombatStats> wrapped)
        : m_wrapped(std::move(wrapped)) {}
};

#endif //ANTWAR_COMBATDECORATOR_H