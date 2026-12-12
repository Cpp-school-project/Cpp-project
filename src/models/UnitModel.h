#ifndef UNITMODEL_H
#define UNITMODEL_H

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>
#include <vector>

#include "units/Unit.h"

class UnitModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("UnitModel vytvari GameController")

public:
    enum Roles {
        TileXRole = Qt::UserRole + 1,
        TileYRole,
        KastaRole,
        OwnerRole,
        HpRole,
        MaxHpRole
    };

    explicit UnitModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setUnits(const std::vector<const Unit *> &units);

private:
    static QString kastaName(Kasty kasta);

    std::vector<const Unit *> m_units;
};

#endif
