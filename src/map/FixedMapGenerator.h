#ifndef FIXEDMAPGENERATOR_H
#define FIXEDMAPGENERATOR_H

#include <string>
#include <vector>

#include "MapGenerator.h"

class FixedMapGenerator : public MapGenerator
{
public:
    FixedMapGenerator();

    std::vector<std::vector<Tile>> generate() const override;

private:
    static TerrainType charToTerrain(char symbol);

    std::vector<std::string> m_rows;
};

#endif
