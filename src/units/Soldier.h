//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_SOLDIER_H
#define ANTWAR_SOLDIER_H


#include "Unit.h"

class Soldier : public Unit {
public:
    Soldier(int x, int y, int owner);
};
#endif //ANTWAR_SOLDIER_H