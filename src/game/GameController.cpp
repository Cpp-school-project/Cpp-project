#include "GameController.h"

#include "combat/BaseCombatStats.h"
#include "combat/CombatResolver.h"
#include "combat/TerrainDecorator.h"
#include "combat/WeatherDecorator.h"
#include "map/FixedMapGenerator.h"
#include "units/MovementValidator.h"
#include "units/UnitFactory.h"

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_map(0, 0)
    , m_weather(WeatherType::Sunny)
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

int GameController::getCurrentPlayer() const
{
    return m_turnManager.getCurrentPlayer();
}

void GameController::startGame()
{
    m_map = m_mapGenerator->generate();
    m_mapModel.reload();
    createStartingUnits();
    m_unitModel.setUnits(getAllUnits());
    m_turnManager.reset();
    emit currentPlayerChanged();
}

bool GameController::moveUnit(int fromX, int fromY, int toX, int toY)
{
    Unit *unit = findUnitAt(fromX, fromY);
    if (unit == nullptr || !m_turnManager.canAct(*unit))
        return false;
    MovementValidator validator(m_map, getAllUnits());
    if (!validator.canMoveTo(*unit, toX, toY))
        return false;
    unit->setPosition(toX, toY);
    unit->setMoved(true);
    m_unitModel.setUnits(getAllUnits());
    endTurn();
    return true;
}

bool GameController::attackUnit(int fromX, int fromY, int toX, int toY)
{
    Unit *attacker = findUnitAt(fromX, fromY);
    Unit *defender = findUnitAt(toX, toY);
    if (attacker == nullptr || defender == nullptr || !m_turnManager.canAct(*attacker))
        return false;
    if (!CombatResolver::attackUnit(*attacker, *createCombatStats(*attacker),
                                    *defender, *createCombatStats(*defender), m_map))
        return false;
    removeDeadUnits();
    endTurn();
    return true;
}

void GameController::endTurn()
{
    m_turnManager.endTurn(m_colonies);
    emit currentPlayerChanged();
}

void GameController::createStartingUnits()
{
    m_colonies.clear();
    m_colonies.emplace_back(0);
    m_colonies.emplace_back(1);

    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::Worker, 0, 3, 0));
    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::Soldier, 0, 4, 0));
    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::WingedAnt, 0, 2, 0));
    m_colonies[0].addUnit(UnitFactory::createUnit(Kasty::Shooter, 0, 5, 0));

    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::Worker, 11, 4, 1));
    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::Soldier, 11, 3, 1));
    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::WingedAnt, 11, 5, 1));
    m_colonies[1].addUnit(UnitFactory::createUnit(Kasty::Shooter, 11, 2, 1));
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

std::unique_ptr<CombatStats> GameController::createCombatStats(const Unit &unit) const
{
    TerrainType terrain = m_map.getTile(unit.getX(), unit.getY()).getTerrain();
    std::unique_ptr<CombatStats> stats = std::make_unique<BaseCombatStats>(unit);
    stats = std::make_unique<TerrainDecorator>(std::move(stats), terrain);
    return std::make_unique<WeatherDecorator>(std::move(stats), m_weather);
}

void GameController::removeDeadUnits()
{
    for (Colony &colony : m_colonies)
        colony.cleanupDestroyed();
    m_unitModel.setUnits(getAllUnits());
}
