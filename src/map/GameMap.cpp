#include "GameMap.h"
#include <stdexcept>

GameMap::GameMap(int width, int height)
    : m_width(width),
    m_height(height),
    m_tiles(width * height, Tile(TerrainType::Grass)) {
}

int GameMap::getWidth() const {
    return m_width;
}

int GameMap::getHeight() const {
    return m_height;
}

bool GameMap::isValidPosition(int x, int y) const {
    return x >= 0 && x < m_width && y >= 0 && y < m_height;
}

const Tile& GameMap::getTile(int x, int y) const {
    if (!isValidPosition(x, y)) {
        throw std::out_of_range("Souradnice jsou mimo mapu");
    }
    return m_tiles[y * m_width + x];
}

void GameMap::setTerrain(int x, int y, TerrainType terrain) {
    if (!isValidPosition(x, y)) {
        return;
    }
    m_tiles[y * m_width + x].setTerrain(terrain);
}