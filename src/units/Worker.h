//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_WORKER_H
#define ANTWAR_WORKER_H

#include "Unit.h"

class Worker : public Unit {
public:
    Worker(int x, int y, int owner);
};
#endif //ANTWAR_WORKER_H