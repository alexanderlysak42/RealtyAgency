#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include <QHash>
#include "core/models/RealEstate.h"

class RealEstatesTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit RealEstatesTableModel(QObject* parent = nullptr);

    void setRealEstates(QVector<RealEstate> realEstates);
    void setSettlementNamesByCode(const QHash<QString, QString>& names);  // ← QString ключ
    [[nodiscard]] const RealEstate& realEstateAt(int row) const { return m_realEstates.at(row); }

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

private:
    QVector<RealEstate>        m_realEstates;
    QHash<QString, QString>    m_settlementNames;  // code -> name
};