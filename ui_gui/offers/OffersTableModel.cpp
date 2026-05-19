#include "OffersTableModel.h"

OffersTableModel::OffersTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void OffersTableModel::setOffers(QVector<Offer> offers)
{
    beginResetModel();
    m_offers = std::move(offers);
    endResetModel();
}

void OffersTableModel::setRealEstateById(const QHash<int, RealEstate>& realEstates)
{
    beginResetModel();
    m_realEstates = realEstates;
    endResetModel();
}

void OffersTableModel::setSettlementNamesByCode(const QHash<QString, QString>& names)
{
    beginResetModel();
    m_settlementNames = names;
    endResetModel();
}

int OffersTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return m_offers.size();
}

int OffersTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 7;
}

QVariant OffersTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) return {};
    if (orientation != Qt::Horizontal) return section + 1;

    switch (section) {
        case 0: return "ID";
        case 1: return "Тип";
        case 2: return "Населений пункт";
        case 3: return "Адреса";
        case 4: return "Кімнат";
        case 5: return "Площа (м²)";
        case 6: return "Ціна";
        default: return {};
    }
}

QVariant OffersTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) return {};
    if (role != Qt::DisplayRole) return {};

    const Offer& offer = m_offers.at(index.row());
    const RealEstate re = m_realEstates.value(offer.realEstateId);

    switch (index.column()) {
        case 0: return offer.id;
        case 1: return toString(re.type);
        case 2: return m_settlementNames.value(re.settlementCode, "<unknown>");
        case 3: return re.address;
        case 4: return (re.type == RealEstateType::Land) ? QVariant("-") : QVariant(re.rooms);
        case 5: return (re.type == RealEstateType::Land) ? re.landArea : re.area;
        case 6: return QString("%1 грн").arg(offer.price, 0, 'f', 0);
        default: return {};
    }
}

void OffersTableModel::sort(int column, Qt::SortOrder order)
{
    beginResetModel();

    auto valueOf = [&](const Offer& offer) -> QString {
        const RealEstate re = m_realEstates.value(offer.realEstateId);
        switch (column) {
            case 0: return QString::number(offer.id);
            case 1: return toString(re.type);
            case 2: return m_settlementNames.value(re.settlementCode, "");
            case 3: return re.address;
            case 4: return QString::number(re.rooms);
            case 5: return QString::number(re.type == RealEstateType::Land ? re.landArea : re.area);
            case 6: return QString::number(offer.price);
            default: return {};
        }
    };

    std::sort(m_offers.begin(), m_offers.end(),
        [&](const Offer& a, const Offer& b) {
            const int cmp = valueOf(a).localeAwareCompare(valueOf(b));
            return order == Qt::AscendingOrder ? cmp < 0 : cmp > 0;
        });

    endResetModel();
}