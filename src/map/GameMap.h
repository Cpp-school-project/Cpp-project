#ifndef GAMEMAP_H
#define GAMEMAP_H

#include <vector>
#include "Tile.h"

class GameMap {
public:
    GameMap(int width = 10, int height = 10);

    int getWidth() const;
    int getHeight() const;
    bool isValidPosition(int x, int y) const;

    const Tile& getTile(int x, int y) const;
    void setTerrain(int x, int y, TerrainType terrain);

private:
    int m_width;
    int m_height;
    std::vector<Tile> m_tiles;
};

#endif // GAMEMAP_H