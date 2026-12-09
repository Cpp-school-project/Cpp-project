#include "Unit.h"
#include <algorithm>

Unit::Unit(int x, int y, int owner, Kasty kasta, int maxHp, int attack, int defense, int moveRange, int attackRange)
    : m_x(x), m_y(y), m_owner(owner), m_kasta(kasta),
      m_hp(maxHp), m_maxHp(maxHp), m_attack(attack), m_defense(defense),
      m_moveRange(moveRange), m_attackRange(attackRange),
      m_hasMoved(false), m_hasAttacked(false) {}

int Unit::getX() const { return m_x; }
int Unit::getY() const { return m_y; }
int Unit::getOwner() const { return m_owner; }
Kasty Unit::getKasta() const { return m_kasta; }
int Unit::getHp() const { return m_hp; }
int Unit::getMaxHp() const { return m_maxHp; }
int Unit::getAttack() const { return m_attack; }
int Unit::getDefense() const { return m_defense; }
int Unit::getMoveRange() const { return m_moveRange; }
int Unit::getAttackRange() const { return m_attackRange; }

bool Unit::hasMoved() const { return m_hasMoved; }
bool Unit::hasAttacked() const { return m_hasAttacked; }
void Unit::setMoved(bool moved) { m_hasMoved = moved; }
void Unit::setAttacked(bool attacked) { m_hasAttacked = attacked; }

void Unit::resetTurn() {
    m_hasMoved = false;
    m_hasAttacked = false;
}

void Unit::setPosition(int x, int y) {
    m_x = x;
    m_y = y;
}

void Unit::takeDamage(int amount) {
    m_hp = std::max(0, m_hp - amount);
}

bool Unit::isAlive() const {
    return m_hp > 0;
}

bool Unit::canCrossWater() const {
    return false;
}