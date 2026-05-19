#include "RegionsTableModel.h"

#include "core/models/Region.h"
#include "ui_gui/common/CategoryUtils.h"

RegionsTableModel::RegionsTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void RegionsTableModel::setRegions(QVector<Region> regions)
{
    beginResetModel();
    tableRegions = std::move(regions);
    endResetModel();
}

void RegionsTableModel::setRealEstates(QVector<RealEstate> realEstates)
{
    beginResetModel();
    endResetModel();
}

void RegionsTableModel::setSettlements(QVector<Settlement> settlements)
{
    beginResetModel();
    endResetModel();
}

int RegionsTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(tableRegions.size());
}

int RegionsTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 4; // Код, Назва, Категорія, Об'єкти нерухомості
}

QVariant RegionsTableModel::headerData(const int section, const Qt::Orientation orientation, const int role) const
{
    if (role != Qt::DisplayRole) return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Код";
            case 1: return "Назва";
            case 2: return "Категорія";
            case 3: return "Об'єкти нерухомості";
            default: return {};
        }
    }

    return section + 1;
}

QVariant RegionsTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid()) return {};

    const auto&[code, name, category] = tableRegions.at(index.row());

    if (index.column() == 3) {

        if (role == Qt::UserRole)
            return code;

        if (role == Qt::DisplayRole) {
            return countRealEstatesForRegion(code);
        }

        return {};
    }

    if (role != Qt::DisplayRole) return {};

    switch (index.column()) {
        case 0: return code;
        case 1: return name;
        case 2: return categoryToText(category);
        default: return {};
    }
}

void RegionsTableModel::sort(const int column, const Qt::SortOrder order)
{
    beginResetModel();

    std::ranges::sort(tableRegions, [&](const Region& a, const Region& b) {
        QString av;
        QString bv;

        switch (column) {
            case 0: av = a.code; bv = b.code; break;
            case 1: av = a.name; bv = b.name; break;
            case 2:
                av = categoryToText(a.category);
                bv = categoryToText(b.category);
                break;
            case 3:
                av = QString::number(countRealEstatesForRegion(a.code));
                bv = QString::number(countRealEstatesForRegion(b.code));
                break;

            default: av = a.name; bv = b.name; break;
        }

        return order == Qt::AscendingOrder
            ? av.localeAwareCompare(bv) < 0
            : av.localeAwareCompare(bv) > 0;
    });

    endResetModel();
}

int RegionsTableModel::countRealEstatesForRegion(const QString& regionCode) {
    return 12;
}
