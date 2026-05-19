#pragma once

#include <QAbstractTableModel>
#include <QVector>

#include "core/models/District.h"

class DistrictsTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit DistrictsTableModel(QObject* parent = nullptr);

    void setDistricts(QVector<District> districts);
    void setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode);

    [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    void sort(int column, Qt::SortOrder order) override;

private:
    [[nodiscard]] QString regionNameFor(const QString& regionCode) const;

private:
    QVector<District> m_districts;
    QHash<QString, QString> m_regionNamesByCode;
};