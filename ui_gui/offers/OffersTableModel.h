#pragma once

#include <QAbstractTableModel>
#include <QVector>
#include <QHash>
#include "core/models/Offer.h"
#include "core/models/RealEstate.h"

class OffersTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit OffersTableModel(QObject* parent = nullptr);

    void setOffers(QVector<Offer> offers);
    void setRealEstateById(const QHash<int, RealEstate>& realEstates);
    void setSettlementNamesByCode(const QHash<QString, QString>& names);

    [[nodiscard]] const Offer& offerAt(int row) const { return m_offers.at(row); }

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

private:
    QVector<Offer>           m_offers;
    QHash<int, RealEstate>   m_realEstates;    // id -> RealEstate
    QHash<QString, QString>  m_settlementNames; // code -> name
};