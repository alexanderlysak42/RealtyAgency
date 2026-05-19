#include "RealEstatesTableModel.h"

RealEstatesTableModel::RealEstatesTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void RealEstatesTableModel::setRealEstates(QVector<RealEstate> realEstates)
{
    beginResetModel();
    m_realEstates = std::move(realEstates);
    endResetModel();
}

void RealEstatesTableModel::setSettlementNamesByCode(const QHash<QString, QString>& names)
{
    beginResetModel();
    m_settlementNames = names;
    endResetModel();
}

int RealEstatesTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return m_realEstates.size();
}

int RealEstatesTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 7;
}

QVariant RealEstatesTableModel::headerData(int section, Qt::Orientation orientation, int role) const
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
        case 6: return "Опис";
        default: return {};
    }
}

QVariant RealEstatesTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) return {};
    if (role != Qt::DisplayRole) return {};

    const RealEstate& re = m_realEstates.at(index.row());

    switch (index.column()) {
        case 0: return re.id;
        case 1: return toString(re.type);
        case 2: return m_settlementNames.value(re.settlementCode, "<unknown>");
        case 3: return re.address;
        case 4: return (re.type == RealEstateType::Land) ? QVariant("-") : QVariant(re.rooms);
        case 5: return (re.type == RealEstateType::Land) ? re.landArea : re.area;
        case 6: return re.description;
        default: return {};
    }
}

void RealEstatesTableModel::sort(int column, Qt::SortOrder order)
{
    beginResetModel();

    auto valueOf = [&](const RealEstate& re) -> QString {
        switch (column) {
            case 0: return QString::number(re.id);
            case 1: return toString(re.type);
            case 2: return m_settlementNames.value(re.settlementCode, "");
            case 3: return re.address;
            case 4: return QString::number(re.rooms);
            case 5: return QString::number(re.type == RealEstateType::Land ? re.landArea : re.area);
            case 6: return re.description;
            default: return {};
        }
    };

    std::sort(m_realEstates.begin(), m_realEstates.end(),
        [&](const RealEstate& a, const RealEstate& b) {
            const int cmp = valueOf(a).localeAwareCompare(valueOf(b));
            return order == Qt::AscendingOrder ? cmp < 0 : cmp > 0;
        });

    endResetModel();
}