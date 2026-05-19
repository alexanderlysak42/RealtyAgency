#include "MatchesTableModel.h"

MatchesTableModel::MatchesTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void MatchesTableModel::setMatches(QVector<MatchResult> matches)
{
    beginResetModel();
    m_matches = std::move(matches);
    endResetModel();
}

void MatchesTableModel::setSettlementNamesByCode(const QHash<QString, QString>& names)
{
    beginResetModel();
    m_settlementNames = names;
    endResetModel();
}

int MatchesTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return m_matches.size();
}

int MatchesTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 8;
}

QVariant MatchesTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) return {};
    if (orientation != Qt::Horizontal) return section + 1;

    switch (section) {
        case 0: return "Тип";
        case 1: return "Населений пункт";
        case 2: return "Адреса";
        case 3: return "Кімнат";
        case 4: return "Площа (м²)";
        case 5: return "Ціна";
        case 6: return "Продавець";
        case 7: return "Покупець";
        default: return {};
    }
}

QVariant MatchesTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) return {};
    if (role != Qt::DisplayRole) return {};

    const MatchResult& r  = m_matches.at(index.row());
    const RealEstate&  re = r.realEstate;

    switch (index.column()) {
        case 0: return toString(re.type);
        case 1: return m_settlementNames.value(re.settlementCode, "<unknown>");
        case 2: return re.address;
        case 3: return (re.type == RealEstateType::Land) ? QVariant("-") : QVariant(re.rooms);
        case 4: return (re.type == RealEstateType::Land) ? re.landArea : re.area;
        case 5: return QString("%1").arg(r.offer.price, 0, 'f', 0);
        case 6: return QString("%1 (%2)").arg(r.offer.contactName, r.offer.contactPhone);
        case 7: return QString("%1 (%2)").arg(r.demand.contactName, r.demand.contactPhone);
        default: return {};
    }
}

void MatchesTableModel::sort(int column, Qt::SortOrder order)
{
    beginResetModel();

    // витягуємо значення для сортування безпосередньо з MatchResult
    // без indexOf (він потребує operator==)
    auto valueOf = [&](const MatchResult& r) -> QString {
        const RealEstate& re = r.realEstate;
        switch (column) {
            case 0: return toString(re.type);
            case 1: return m_settlementNames.value(re.settlementCode, "");
            case 2: return re.address;
            case 3: return QString::number(re.rooms);
            case 4: return QString::number(re.type == RealEstateType::Land ? re.landArea : re.area);
            case 5: return QString::number(r.offer.price, 'f', 0);
            case 6: return r.offer.contactName;
            case 7: return r.demand.contactName;
            default: return {};
        }
    };

    std::sort(m_matches.begin(), m_matches.end(),
        [&](const MatchResult& a, const MatchResult& b) {
            const QString av = valueOf(a);
            const QString bv = valueOf(b);
            const int cmp = av.localeAwareCompare(bv);
            return order == Qt::AscendingOrder ? cmp < 0 : cmp > 0;
        });

    endResetModel();
}