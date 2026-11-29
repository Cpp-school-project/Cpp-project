#ifndef GAMEMAP_H
#define GAMEMAP_H

#include <vector>

#include "MapGenerator.h"
#include "Tile.h"

class GameMap
{
public:
    void generate(const MapGenerator &generator);

    int getWidth() const;
    int getHeight() const;
    bool isValidPosition(int x, int y) const;
    const Tile &getTile(int x, int y) const;

private:
    std::vector<std::vector<Tile>> m_grid;
};

#endif
