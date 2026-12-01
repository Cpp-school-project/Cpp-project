#include "MovementValidator.h"
#include "map/TerrainType.h"
#include <cmath>

bool MovementValidator::canMoveTo(const Unit& unit,
                                  int targetX,
                                  int targetY,
                                  const GameMap& map,
                                  const std::vector<std::unique_ptr<Unit>>& allUnits) {
    if (!map.isValidPosition(targetX, targetY)) {
        return false;
    }

    int distance = std::abs(targetX - unit.getX()) + std::abs(targetY - unit.getY());
    if (distance == 0 || distance > unit.getMoveRange()) {
        return false;
    }

    TerrainType terrain = map.getTile(targetX, targetY).getTerrain();
    if (terrain == TerrainType::Water && !unit.canCrossWater()) {
        return false;
    }

    for (const auto& other : allUnits) {
        if (other && other->isAlive() && other->getX() == targetX && other->getY() == targetY) {
            return false;
        }
    }

    return true;
}