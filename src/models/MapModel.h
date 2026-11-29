#ifndef MAPMODEL_H
#define MAPMODEL_H

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

#include "map/GameMap.h"

class MapModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("MapModel vytvari GameController")
    Q_PROPERTY(int columns READ getColumns NOTIFY columnsChanged)

public:
    enum Roles {
        TerrainRole = Qt::UserRole + 1
    };

    explicit MapModel(const GameMap *map, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int getColumns() const;
    void reload();

signals:
    void columnsChanged();

private:
    static QString terrainName(TerrainType terrain);

    const GameMap *m_map;
};

#endif
