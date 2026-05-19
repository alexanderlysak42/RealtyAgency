#include "SettlementsTableModel.h"
#include "ui_gui/common/CategoryUtils.h"

SettlementsTableModel::SettlementsTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void SettlementsTableModel::setSettlements(QVector<Settlement> settlements)
{
    beginResetModel();
    m_settlements = std::move(settlements);
    endResetModel();
}

void SettlementsTableModel::setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode)
{
    beginResetModel();
    m_regionNamesByCode = regionNamesByCode;
    endResetModel();
}

void SettlementsTableModel::setDistrictNamesByCode(const QHash<QString, QString>& districtNamesByCode)
{
    beginResetModel();
    m_districtNamesByCode = districtNamesByCode;
    endResetModel();
}

void SettlementsTableModel::setTerritorialCommunityNamesByCode(const QHash<QString, QString>& territorialCommunityNamesByCode)
{
    beginResetModel();
    m_territorialCommunityNamesByCode = territorialCommunityNamesByCode;
    endResetModel();
}

int SettlementsTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return m_settlements.size();
}

int SettlementsTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 7; // Region, District, Territorial Community, Settlement, Code, Category, RealEstates
}

QVariant SettlementsTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Область";
            case 1: return "Район";
            case 2: return "Територіальна громада";
            case 3: return "Код";
            case 4: return "Назва";
            case 5: return "Категорія";
            case 6: return "Об'єкти нерухомості";
            default: return {};
        }
    }

    return section + 1;
}

QVariant SettlementsTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) return {};

    const Settlement& settlement = m_settlements.at(index.row());

    if (index.column() == 6) {
        if (role == Qt::UserRole)
            return settlement.code;
        return {};
    }

    if (role != Qt::DisplayRole) return {};

    switch (index.column()) {
        case 0: return regionNameFor(settlement.regionCode);
        case 1: return districtNameFor(settlement.districtCode);
        case 2: return territorialCommunityNameFor(settlement.territorialCommunityCode);
        case 3: return settlement.code;
        case 4: return settlement.name;
        case 5: return categoryToText(settlement.category);
        default: return {};
    }
}

void SettlementsTableModel::sort(int column, Qt::SortOrder order)
{
    beginResetModel();

    std::sort(m_settlements.begin(), m_settlements.end(),
        [&](const Settlement& a, const Settlement& b) {
            QString av;
            QString bv;

            switch (column) {
                case 0:
                    av = regionNameFor(a.regionCode);
                    bv = regionNameFor(b.regionCode);
                    break;
                case 1:
                    av = districtNameFor(a.districtCode);
                    bv = districtNameFor(b.districtCode);
                    break;
                case 2:
                    av = territorialCommunityNameFor(a.territorialCommunityCode);
                    bv = territorialCommunityNameFor(b.territorialCommunityCode);
                    break;
                case 3:
                    av = a.name;
                    bv = b.name;
                    break;
                case 4:
                    av = a.code;
                    bv = b.code;
                    break;
                case 5:
                    av = categoryToText(a.category);
                    bv = categoryToText(b.category);
                    break;
                default:
                    av = a.name;
                    bv = b.name;
                    break;
            }

            if (order == Qt::AscendingOrder)
                return av.localeAwareCompare(bv) < 0;

            return av.localeAwareCompare(bv) > 0;
        });

    endResetModel();
}


QString SettlementsTableModel::regionNameFor(const QString& regionCode) const
{
    return m_regionNamesByCode.value(regionCode, "<unknown>");
}

QString SettlementsTableModel::districtNameFor(const QString& districtCode) const
{
    return m_districtNamesByCode.value(districtCode, "<unknown>");
}

QString SettlementsTableModel::territorialCommunityNameFor(const QString& territorialCommunityCode) const
{
    return m_territorialCommunityNamesByCode.value(territorialCommunityCode, "<unknown>");
}