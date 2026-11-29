#ifndef TILE_H
#define TILE_H

#include "TerrainType.h"

class Tile {
public:
    explicit Tile(TerrainType terrain = TerrainType::Grass);

    TerrainType getTerrain() const;
    void setTerrain(TerrainType terrain);

private:
    TerrainType m_terrain;
};

#endif // TILE_H