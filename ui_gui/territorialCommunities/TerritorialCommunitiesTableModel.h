#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include "core/models/TerritorialCommunity.h"

class TerritorialCommunitiesTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit TerritorialCommunitiesTableModel(QObject* parent = nullptr);

    void setTerritorialCommunities(QVector<TerritorialCommunity> territorialCommunities);
    void setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode);
    void setDistrictNamesByCode(const QHash<QString, QString>& districtNamesByCode);

    [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
    [[nodiscard]] int columnCount(const QModelIndex& parent) const override;
    [[nodiscard]] QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
    void sort(int column, Qt::SortOrder order) override;

private:
    [[nodiscard]] QString regionNameFor(const QString& regionCode) const;
    [[nodiscard]] QString districtNameFor(const QString& districtCode) const;

    QVector<TerritorialCommunity> m_territorial_communities;
    QHash<QString, QString> m_regionNamesByCode;
    QHash<QString, QString> m_districtNamesByCode;
};