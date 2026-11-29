#include "FixedMapGenerator.h"

// . trava, : pisek, # kameni, * listi, ~ voda (louze)
FixedMapGenerator::FixedMapGenerator()
    : m_rows{
        "....**......",
        ".##..::..~~.",
        ".#...::...~.",
        "...*....*...",
        "...*....*...",
        ".~...::...#.",
        ".~~..::..##.",
        "......**....",
    }
{
}

GameMap FixedMapGenerator::generate() const
{
    int height = static_cast<int>(m_rows.size());
    int width = static_cast<int>(m_rows[0].size());

    GameMap map(width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++)
            map.setTerrain(x, y, charToTerrain(m_rows[y][x]));
    }
    return map;
}

TerrainType FixedMapGenerator::charToTerrain(char symbol)
{
    switch (symbol) {
    case ':':
        return TerrainType::Sand;
    case '#':
        return TerrainType::Stone;
    case '*':
        return TerrainType::Leaf;
    case '~':
        return TerrainType::Water;
    default:
        return TerrainType::Grass;
    }
}
