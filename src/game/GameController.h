#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <memory>
#include <vector>

#include "colony/Colony.h"
#include "map/GameMap.h"
#include "map/MapGenerator.h"
#include "models/MapModel.h"
#include "models/UnitModel.h"

class GameController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("GameController se vytvari v main.cpp")
    Q_PROPERTY(MapModel *mapModel READ getMapModel CONSTANT)
    Q_PROPERTY(UnitModel *unitModel READ getUnitModel CONSTANT)

public:
    explicit GameController(QObject *parent = nullptr);

    MapModel *getMapModel();
    UnitModel *getUnitModel();

    Q_INVOKABLE void startGame();
    Q_INVOKABLE bool moveUnit(int fromX, int fromY, int toX, int toY);

private:
    void createStartingUnits();
    Unit *findUnitAt(int x, int y);
    std::vector<const Unit *> getAllUnits() const;

    GameMap m_map;
    std::unique_ptr<MapGenerator> m_mapGenerator;
    MapModel m_mapModel;
    std::vector<Colony> m_colonies;
    UnitModel m_unitModel;
};

#endif
