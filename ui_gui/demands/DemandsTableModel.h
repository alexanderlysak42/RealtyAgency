#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include "core/models/Demand.h"

class DemandsTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit DemandsTableModel(QObject* parent = nullptr);

    void setDemands(QVector<Demand> demands);

    [[nodiscard]] const Demand& demandAt(int row) const { return m_demands.at(row); }

    [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    void sort(int column, Qt::SortOrder order) override;

private:
    QVector<Demand> m_demands;
};