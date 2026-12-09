//
// Created by strih on 27.11.2026.
//

#ifndef CPP_PROJECT_UNIT_H
#define CPP_PROJECT_UNIT_H

#include "Kasty.h"

class Unit {
private:
    int m_x;
    int m_y;
    int m_owner;
    Kasty m_kasta;
    int m_hp;
    int m_maxHp;
    int m_attack;
    int m_defense;
    int m_moveRange;
    int m_attackRange;
    bool m_hasMoved;
    bool m_hasAttacked;

public:
    Unit(int x, int y, int owner, Kasty kasta, int maxHp, int attack, int defense, int moveRange, int attackRange = 1);
    virtual ~Unit() = default;

    int getX() const;
    int getY() const;
    int getOwner() const;
    Kasty getKasta() const;
    int getHp() const;
    int getMaxHp() const;
    int getAttack() const;
    int getDefense() const;
    int getMoveRange() const;
    int getAttackRange() const;

    bool hasMoved() const;
    bool hasAttacked() const;
    void setMoved(bool moved);
    void setAttacked(bool attacked);
    void resetTurn();

    void setPosition(int x, int y);
    void takeDamage(int amount);
    bool isAlive() const;
    virtual bool canCrossWater() const;
};
#endif //CPP_PROJECT_UNIT_H