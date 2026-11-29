#ifndef MAPGENERATOR_H
#define MAPGENERATOR_H

#include "GameMap.h"

class MapGenerator
{
public:
    virtual ~MapGenerator() = default;

    virtual GameMap generate() const = 0;
};

#endif
