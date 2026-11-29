#include "FixedMapGenerator.h"

// . trava, : pisek, # kameni, * listi, ~ louze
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

std::vector<std::vector<Tile>> FixedMapGenerator::generate() const
{
    std::vector<std::vector<Tile>> grid;
    for (const std::string &row : m_rows) {
        std::vector<Tile> tiles;
        for (char symbol : row)
            tiles.push_back(Tile(charToTerrain(symbol)));
        grid.push_back(tiles);
    }
    return grid;
}

TerrainType FixedMapGenerator::charToTerrain(char symbol)
{
    switch (symbol) {
    case ':':
        return TerrainType::Sand;
    case '#':
        return TerrainType::Stone;
    case '*':
        return TerrainType::Leaves;
    case '~':
        return TerrainType::Puddle;
    default:
        return TerrainType::Grass;
    }
}
