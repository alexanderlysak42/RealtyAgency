#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include "core/models/Settlement.h"

class SettlementsTableModel: public QAbstractTableModel {
    Q_OBJECT

    public:
    explicit SettlementsTableModel(QObject *parent = nullptr);

    void setSettlements(QVector<Settlement> settlement);

    void setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode);
    void setDistrictNamesByCode(const QHash<QString, QString>& districtNamesByCode);
    void setTerritorialCommunityNamesByCode(const QHash<QString, QString>& territorialCommunityNamesByCode);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

private:
    [[nodiscard]] QString regionNameFor(const QString& regionCode) const;
    [[nodiscard]] QString districtNameFor(const QString& districtCode) const;
    [[nodiscard]] QString territorialCommunityNameFor(const QString& territorialCommunityCode) const;


private:
    QVector<Settlement> m_settlements;
    QHash<QString, QString> m_regionNamesByCode;
    QHash<QString, QString> m_districtNamesByCode;
    QHash<QString, QString> m_territorialCommunityNamesByCode;
};
