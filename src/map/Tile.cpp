#include "Tile.h"

Tile::Tile(TerrainType terrain)
    : m_terrain(terrain)
{
}

TerrainType Tile::getTerrain() const
{
    return m_terrain;
}

void Tile::setTerrain(TerrainType terrain)
{
    m_terrain = terrain;
}
