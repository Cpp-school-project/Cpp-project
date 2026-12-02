#include "Chamber.h"
#include <algorithm>

Chamber::Chamber(int x, int y, int owner, ChamberType type, int maxHp)
    : m_x(x), m_y(y), m_owner(owner), m_type(type), m_hp(maxHp), m_maxHp(maxHp) {}

int Chamber::getX() const { return m_x; }
int Chamber::getY() const { return m_y; }
int Chamber::getOwner() const { return m_owner; }
ChamberType Chamber::getType() const { return m_type; }
int Chamber::getHp() const { return m_hp; }
int Chamber::getMaxHp() const { return m_maxHp; }

void Chamber::takeDamage(int amount) {
    m_hp = std::max(0, m_hp - amount);
}

bool Chamber::isAlive() const {
    return m_hp > 0;
}

int Chamber::getBuildCost(ChamberType type) {
    switch (type) {
        case ChamberType::QueenChamber: return 0;
        case ChamberType::Hatchery:     return 30;
        case ChamberType::Pantry:       return 25;
        case ChamberType::Barracks:     return 40;
        case ChamberType::AcidLab:      return 50;
        default:                        return 0;
    }
}