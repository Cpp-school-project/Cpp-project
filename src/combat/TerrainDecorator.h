#ifndef ANTWAR_TERRAINDECORATOR_H
#define ANTWAR_TERRAINDECORATOR_H

#include "CombatDecorator.h"
#include "map/TerrainType.h"

class TerrainDecorator : public CombatDecorator {
private:
    TerrainType m_terrain;

public:
    TerrainDecorator(std::unique_ptr<CombatStats> wrapped, TerrainType terrain);

    int getAttack() const override;
    int getDefense() const override;
    int getAttackRange() const override;
};

#endif // ANTWAR_TERRAINDECORATOR_H