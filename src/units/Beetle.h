//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_BEETLE_H
#define ANTWAR_BEETLE_H


#include "Unit.h"

class Beetle : public Unit {
public:
    Beetle(int x, int y, int owner);
    bool canCrossWater() const override;
};
#endif //ANTWAR_BEETLE_H