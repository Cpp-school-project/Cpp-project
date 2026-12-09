//
// Created by strih on 02.12.2026.
//

#ifndef ANTWAR_COLONY_H
#define ANTWAR_COLONY_H

#include "Chamber.h"
#include "units/Unit.h"
#include "units/Kasty.h"
#include <vector>
#include <memory>

class Colony {
private:
    int m_owner;
    int m_food;
    std::vector<std::unique_ptr<Unit>> m_units;
    std::vector<std::unique_ptr<Chamber>> m_chambers;

public:
    Colony(int owner, int initialFood = 100);

    int getOwner() const;
    int getFood() const;
    const std::vector<std::unique_ptr<Unit>>& getUnits() const;
    const std::vector<std::unique_ptr<Chamber>>& getChambers() const;
    Unit* getUnitAt(int x, int y);

    void addFood(int amount);
    bool spendFood(int amount);

    bool hasChamber(ChamberType type) const;
    bool canBuildChamber(ChamberType type) const;
    bool buildChamber(ChamberType type, int x, int y);

    bool canSpawnUnit(Kasty kasta) const;
    bool spawnUnit(Kasty kasta, int x, int y);
    void addUnit(std::unique_ptr<Unit> unit);
    void cleanupDestroyed();
    bool isDefeated() const;
    void resetUnitsTurn();
};
#endif //ANTWAR_COLONY_H