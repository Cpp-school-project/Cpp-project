//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_SHOOTER_H
#define ANTWAR_SHOOTER_H


#include "Unit.h"

class Shooter : public Unit {
public:
    Shooter(int x, int y, int owner);
};

#endif //ANTWAR_SHOOTER_H