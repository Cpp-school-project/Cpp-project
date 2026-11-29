#ifndef MAPGENERATOR_H
#define MAPGENERATOR_H

#include <vector>

#include "Tile.h"

class MapGenerator
{
public:
    virtual ~MapGenerator() = default;

    virtual std::vector<std::vector<Tile>> generate() const = 0;
};

#endif
