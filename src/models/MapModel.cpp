#include "MapModel.h"

MapModel::MapModel(const GameMap *map, QObject *parent)
    : QAbstractListModel(parent)
    , m_map(map)
{
}

int MapModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_map->getWidth() * m_map->getHeight();
}

QVariant MapModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != TerrainRole)
        return QVariant();

    int x = index.row() % m_map->getWidth();
    int y = index.row() / m_map->getWidth();
    return terrainName(m_map->getTile(x, y).getTerrain());
}

QHash<int, QByteArray> MapModel::roleNames() const
{
    return {{TerrainRole, "terrain"}};
}

int MapModel::columns() const
{
    return m_map->getWidth();
}

void MapModel::reload()
{
    beginResetModel();
    endResetModel();
    emit columnsChanged();
}

QString MapModel::terrainName(TerrainType terrain)
{
    switch (terrain) {
    case TerrainType::Sand:
        return "sand";
    case TerrainType::Stone:
        return "stone";
    case TerrainType::Leaves:
        return "leaves";
    case TerrainType::Puddle:
        return "puddle";
    default:
        return "grass";
    }
}
