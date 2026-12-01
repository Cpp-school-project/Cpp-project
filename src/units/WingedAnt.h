//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_WINGEDANT_H
#define ANTWAR_WINGEDANT_H


#include "Unit.h"

class WingedAnt : public Unit {
public:
    WingedAnt(int x, int y, int owner);
    bool canCrossWater() const override;
};

#endif //ANTWAR_WINGEDANT_H