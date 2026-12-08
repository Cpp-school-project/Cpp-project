#include "GameController.h"

#include "map/FixedMapGenerator.h"
#include "units/MovementValidator.h"
#include "units/UnitFactory.h"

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

UnitModel *GameController::getUnitModel()
{
    return &m_unitModel;
}

void GameController::startGame()
{
    m_map = m_mapGenerator->generate();
    m_mapModel.reload();
    createStartingUnits();
    m_unitModel.setUnits(getAllUnits());
}

bool GameController::moveUnit(int fromX, int fromY, int toX, int toY)
{
    Unit *unit = findUnitAt(fromX, fromY);
    MovementValidator validator(m_map, getAllUnits());
    if (unit == nullptr || !validator.canMoveTo(*unit, toX, toY))
        return false;
    unit->setPosition(toX, toY);
    m_unitModel.setUnits(getAllUnits());
    return true;
}

void GameController::createStartingUnits()
{
    m_colonies.clear();
    m_colonies.emplace_back(0);
    m_colonies.emplace_back(1);

    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::Worker, 0, 3, 0));
    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::Soldier, 0, 4, 0));
    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::WingedAnt, 0, 2, 0));

    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::Worker, 11, 4, 1));
    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::Soldier, 11, 3, 1));
    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::WingedAnt, 11, 5, 1));
}

Unit *GameController::findUnitAt(int x, int y)
{
    for (Colony &colony : m_colonies) {
        Unit *unit = colony.getUnitAt(x, y);
        if (unit != nullptr)
            return unit;
    }
    return nullptr;
}

std::vector<const Unit *> GameController::getAllUnits() const
{
    std::vector<const Unit *> units;
    for (const Colony &colony : m_colonies) {
        for (const auto &unit : colony.getUnits())
            units.push_back(unit.get());
    }
    return units;
}
