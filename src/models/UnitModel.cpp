#include "UnitModel.h"

UnitModel::UnitModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int UnitModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return static_cast<int>(m_units.size());
}

QVariant UnitModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    const Unit *unit = m_units[index.row()];
    switch (role) {
    case TileXRole:
        return unit->getX();
    case TileYRole:
        return unit->getY();
    case KastaRole:
        return kastaName(unit->getKasta());
    case OwnerRole:
        return unit->getOwner();
    case HpRole:
        return unit->getHp();
    case MaxHpRole:
        return unit->getMaxHp();
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> UnitModel::roleNames() const
{
    return {{TileXRole, "tileX"}, {TileYRole, "tileY"}, {KastaRole, "kasta"},
            {OwnerRole, "owner"}, {HpRole, "hp"}, {MaxHpRole, "maxHp"}};
}

void UnitModel::setUnits(const std::vector<const Unit *> &units)
{
    beginResetModel();
    m_units = units;
    endResetModel();
}

QString UnitModel::kastaName(Kasty kasta)
{
    switch (kasta) {
    case Kasty::Soldier:
        return "soldier";
    case Kasty::Shooter:
        return "shooter";
    case Kasty::WingedAnt:
        return "wingedAnt";
    case Kasty::Beetle:
        return "beetle";
    default:
        return "worker";
    }
}
