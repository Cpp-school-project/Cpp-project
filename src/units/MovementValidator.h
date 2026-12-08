//
// Created by strih on 01.12.2026.
//

#ifndef ANTWAR_MOVEMENTVALIDATOR_H
#define ANTWAR_MOVEMENTVALIDATOR_H


#include "Unit.h"
#include "map/GameMap.h"
#include <vector>

class MovementValidator {
public:
    MovementValidator(const GameMap& map, const std::vector<const Unit*>& allUnits);

    bool canMoveTo(const Unit& unit, int targetX, int targetY) const;

private:
    bool canReach(const Unit& unit, int x, int y, int targetX, int targetY, int stepsLeft) const;
    bool isPassable(const Unit& unit, int x, int y) const;

    const GameMap& m_map;
    std::vector<const Unit*> m_allUnits;
};
#endif //ANTWAR_MOVEMENTVALIDATOR_H
