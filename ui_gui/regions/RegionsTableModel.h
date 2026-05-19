#pragma once

#include <QAbstractTableModel>

#include "core/models/Region.h"
#include "core/models/RealEstate.h"
#include "core/models/Settlement.h"

class RegionsTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit RegionsTableModel(QObject* parent = nullptr);

    void setRegions(QVector<Region> regions);
    void setRealEstates(QVector<RealEstate> realEstates);
    void setSettlements(QVector<Settlement> settlements);

    [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    void sort(int column, Qt::SortOrder order) override;

private:
    QVector<Region> tableRegions;
    QVector<RealEstate> tableRealEstates;
    QVector<Settlement> tableSettlements;

    static int countRealEstatesForRegion(const QString& regionCode);
};
