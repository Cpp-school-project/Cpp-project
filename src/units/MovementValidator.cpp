#include "MovementValidator.h"
#include "map/TerrainType.h"

MovementValidator::MovementValidator(const GameMap& map, const std::vector<const Unit*>& allUnits)
    : m_map(map), m_allUnits(allUnits) {}

bool MovementValidator::canMoveTo(const Unit& unit, int targetX, int targetY) const {
    if (!isPassable(unit, targetX, targetY)) {
        return false;
    }
    return canReach(unit, unit.getX(), unit.getY(), targetX, targetY, unit.getMoveRange());
}

// zkousi vsechny cesty po jednom poli, dokud nedojdou kroky
bool MovementValidator::canReach(const Unit& unit, int x, int y, int targetX, int targetY, int stepsLeft) const {
    if (x == targetX && y == targetY) {
        return true;
    }
    if (stepsLeft == 0) {
        return false;
    }

    const int dx[] = {1, -1, 0, 0};
    const int dy[] = {0, 0, 1, -1};
    for (int i = 0; i < 4; i++) {
        int nextX = x + dx[i];
        int nextY = y + dy[i];
        if (isPassable(unit, nextX, nextY) && canReach(unit, nextX, nextY, targetX, targetY, stepsLeft - 1)) {
            return true;
        }
    }
    return false;
}

bool MovementValidator::isPassable(const Unit& unit, int x, int y) const {
    if (!m_map.isValidPosition(x, y)) {
        return false;
    }
    if (m_map.getTile(x, y).getTerrain() == TerrainType::Water && !unit.canCrossWater()) {
        return false;
    }
    for (const Unit* other : m_allUnits) {
        if (other->isAlive() && other->getX() == x && other->getY() == y) {
            return false;
        }
    }
    return true;
}
