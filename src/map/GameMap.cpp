#include "GameMap.h"

void GameMap::generate(const MapGenerator &generator)
{
    m_grid = generator.generate();
}

int GameMap::getWidth() const
{
    if (m_grid.empty())
        return 0;
    return static_cast<int>(m_grid[0].size());
}

int GameMap::getHeight() const
{
    return static_cast<int>(m_grid.size());
}

bool GameMap::isValidPosition(int x, int y) const
{
    return x >= 0 && y >= 0 && x < getWidth() && y < getHeight();
}

const Tile &GameMap::getTile(int x, int y) const
{
    return m_grid[y][x];
}
