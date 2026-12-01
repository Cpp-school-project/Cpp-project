//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_MOVEMENTVALIDATOR_H
#define ANTWAR_MOVEMENTVALIDATOR_H


#include "Unit.h"
#include "map/GameMap.h"
#include <vector>
#include <memory>

class MovementValidator {
public:
    static bool canMoveTo(const Unit& unit,
                          int targetX,
                          int targetY,
                          const GameMap& map,
                          const std::vector<std::unique_ptr<Unit>>& allUnits);
};
#endif //ANTWAR_MOVEMENTVALIDATOR_H