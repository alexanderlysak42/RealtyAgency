#include "TerritorialCommunitiesTableModel.h"
#include "ui_gui/common/CategoryUtils.h"

TerritorialCommunitiesTableModel::TerritorialCommunitiesTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void TerritorialCommunitiesTableModel::setTerritorialCommunities(QVector<TerritorialCommunity> territorialCommunities)
{
    beginResetModel();
    m_territorial_communities = std::move(territorialCommunities);
    endResetModel();
}

void TerritorialCommunitiesTableModel::setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode)
{
    beginResetModel();
    m_regionNamesByCode = regionNamesByCode;
    endResetModel();
}

void TerritorialCommunitiesTableModel::setDistrictNamesByCode(const QHash<QString, QString>& districtNamesByCode)
{
    beginResetModel();
    m_districtNamesByCode = districtNamesByCode;
    endResetModel();
}

int TerritorialCommunitiesTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_territorial_communities.size());
}

int TerritorialCommunitiesTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 6; // Область, Район, Код, Назва, Категорія, Об'єкти нерухомості
}

QVariant TerritorialCommunitiesTableModel::headerData(const int section, const Qt::Orientation orientation, const int role) const
{
    if (role != Qt::DisplayRole) return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Область";
            case 1: return "Район";
            case 2: return "Код";
            case 3: return "Назва";
            case 4: return "Категорія";
            case 5: return "Об'єкти нерухомості";
            default: return {};
        }
    }

    return section + 1;
}

QVariant TerritorialCommunitiesTableModel::data(const QModelIndex& index, const int role) const
{
    if (!index.isValid()) return {};

    const auto&[code, regionCode, districtCode, name, category] = m_territorial_communities.at(index.row());

    if (index.column() == 5) {
        if (role == Qt::UserRole)
            return code;
        return {};
    }

    if (role != Qt::DisplayRole) return {};

    switch (index.column()) {
        case 0: return regionNameFor(regionCode);
        case 1: return districtNameFor(districtCode);
        case 2: return code;
        case 3: return name;
        case 4: return categoryToText(category);
        default: return {};
    }
}

void TerritorialCommunitiesTableModel::sort(const int column, const Qt::SortOrder order)
{
    beginResetModel();

    std::ranges::sort(m_territorial_communities, [&](const TerritorialCommunity& a, const TerritorialCommunity& b) {
        QString av;
        QString bv;

        switch (column) {
            case 0: av = regionNameFor(a.regionCode); bv = regionNameFor(b.regionCode); break;
            case 1: av = districtNameFor(a.districtCode); bv = districtNameFor(b.districtCode); break;
            case 2: av = a.code; bv = b.code; break;
            case 3: av = a.name; bv = b.name; break;
            case 4: av = categoryToText(a.category); bv = categoryToText(b.category); break;
            default: av = a.name; bv = b.name; break;
        }

        return order == Qt::AscendingOrder
            ? av.localeAwareCompare(bv) < 0
            : av.localeAwareCompare(bv) > 0;
    });

    endResetModel();
}

QString TerritorialCommunitiesTableModel::regionNameFor(const QString& regionCode) const
{
    return m_regionNamesByCode.value(regionCode, "<unknown>");
}

QString TerritorialCommunitiesTableModel::districtNameFor(const QString& districtCode) const
{
    return m_districtNamesByCode.value(districtCode, "<unknown>");
}