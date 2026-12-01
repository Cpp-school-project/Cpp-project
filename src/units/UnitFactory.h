//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_UNITFACTORY_H
#define ANTWAR_UNITFACTORY_H


#include "Unit.h"
#include "Kasty.h"
#include <memory>

class UnitFactory {
public:
    static std::unique_ptr<Unit> createUnit(Kasty kasta, int x, int y, int owner);
    static int getFoodCost(Kasty kasta);
};

#endif //ANTWAR_UNITFACTORY_H