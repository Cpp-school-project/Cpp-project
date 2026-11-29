#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <memory>

#include "map/GameMap.h"
#include "map/MapGenerator.h"
#include "models/MapModel.h"

class GameController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("GameController se vytvari v main.cpp")
    Q_PROPERTY(MapModel *mapModel READ getMapModel CONSTANT)

public:
    explicit GameController(QObject *parent = nullptr);

    MapModel *getMapModel();

    Q_INVOKABLE void startGame();

private:
    GameMap m_map;
    std::unique_ptr<MapGenerator> m_mapGenerator;
    MapModel m_mapModel;
};

#endif
