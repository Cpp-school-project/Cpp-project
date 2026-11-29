#include "GameController.h"

#include "map/FixedMapGenerator.h"

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_map(0, 0)
    , m_mapGenerator(std::make_unique<FixedMapGenerator>())
    , m_mapModel(&m_map)
{
}

MapModel *GameController::getMapModel()
{
    return &m_mapModel;
}

void GameController::startGame()
{
    m_map = m_mapGenerator->generate();
    m_mapModel.reload();
}
