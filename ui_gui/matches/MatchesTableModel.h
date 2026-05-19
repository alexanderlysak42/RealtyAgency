#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include <QHash>

#include "core/models/MatchResult.h"

class MatchesTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit MatchesTableModel(QObject* parent = nullptr);

    void setMatches(QVector<MatchResult> matches);
    void setSettlementNamesByCode(const QHash<QString, QString>& names);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

private:
    QVector<MatchResult>    m_matches;
    QHash<QString, QString> m_settlementNames;
};