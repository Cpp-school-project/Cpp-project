//
// Created by strih on 02.12.2026.
//

#ifndef ANTWAR_CHAMBER_H
#define ANTWAR_CHAMBER_H


#include "ChamberType.h"

class Chamber {
private:
    int m_x;
    int m_y;
    int m_owner;
    ChamberType m_type;
    int m_hp;
    int m_maxHp;

public:
    Chamber(int x, int y, int owner, ChamberType type, int maxHp = 100);

    int getX() const;
    int getY() const;
    int getOwner() const;
    ChamberType getType() const;
    int getHp() const;
    int getMaxHp() const;

    void takeDamage(int amount);
    bool isAlive() const;

    static int getBuildCost(ChamberType type);
};
#endif //ANTWAR_CHAMBER_H