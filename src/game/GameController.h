#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <memory>
#include <vector>

#include "TurnManager.h"
#include "colony/Colony.h"
#include "combat/CombatStats.h"
#include "map/GameMap.h"
#include "map/MapGenerator.h"
#include "map/WeatherType.h"
#include "models/MapModel.h"
#include "models/UnitModel.h"

class GameController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("GameController se vytvari v main.cpp")
    Q_PROPERTY(MapModel *mapModel READ getMapModel CONSTANT)
    Q_PROPERTY(UnitModel *unitModel READ getUnitModel CONSTANT)
    Q_PROPERTY(int currentPlayer READ getCurrentPlayer NOTIFY currentPlayerChanged)

public:
    explicit GameController(QObject *parent = nullptr);

    MapModel *getMapModel();
    UnitModel *getUnitModel();
    int getCurrentPlayer() const;

    Q_INVOKABLE void startGame();
    Q_INVOKABLE bool moveUnit(int fromX, int fromY, int toX, int toY);
    Q_INVOKABLE bool attackUnit(int fromX, int fromY, int toX, int toY);
    Q_INVOKABLE void endTurn();

signals:
    void currentPlayerChanged();

private:
    void createStartingUnits();
    Unit *findUnitAt(int x, int y);
    std::vector<const Unit *> getAllUnits() const;
    std::unique_ptr<CombatStats> createCombatStats(const Unit &unit) const;
    void removeDeadUnits();

    GameMap m_map;
    WeatherType m_weather;
    std::unique_ptr<MapGenerator> m_mapGenerator;
    MapModel m_mapModel;
    std::vector<Colony> m_colonies;
    UnitModel m_unitModel;
    TurnManager m_turnManager;
};

#endif
