#include "DistrictsTableModel.h"
#include "ui_gui/common/CategoryUtils.h"

DistrictsTableModel::DistrictsTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void DistrictsTableModel::setDistricts(QVector<District> districts)
{
    beginResetModel();
    m_districts = std::move(districts);
    endResetModel();
}

void DistrictsTableModel::setRegionNamesByCode(const QHash<QString, QString>& regionNamesByCode)
{
    beginResetModel();
    m_regionNamesByCode = regionNamesByCode;
    endResetModel();
}

int DistrictsTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_districts.size());
}

int DistrictsTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 5; // Область, Код, Назва, Категорія, Об'єкти нерухомості
}

QVariant DistrictsTableModel::headerData(const int section, const Qt::Orientation orientation, const int role) const
{
    if (role != Qt::DisplayRole) return {};

    if (orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return "Область";
            case 1: return "Код";
            case 2: return "Назва";
            case 3: return "Категорія";
            case 4: return "Об'єкти нерухомості";
            default: return {};
        }
    }

    return section + 1;
}

QVariant DistrictsTableModel::data(const QModelIndex& index, const int role) const
{
    if (!index.isValid()) return {};

    const auto&[code, regionCode, name, category] = m_districts.at(index.row());

    if (index.column() == 4) {
        if (role == Qt::UserRole)
            return code;
        return {};
    }

    if (role != Qt::DisplayRole) return {};

    switch (index.column()) {
        case 0: return regionNameFor(regionCode);
        case 1: return code;
        case 2: return name;
        case 3: return categoryToText(category);
        default: return {};
    }
}

void DistrictsTableModel::sort(const int column, const Qt::SortOrder order)
{
    beginResetModel();

    std::ranges::sort(m_districts, [&](const District& a, const District& b) {
        QString av;
        QString bv;

        switch (column) {
            case 0: av = regionNameFor(a.regionCode); bv = regionNameFor(b.regionCode); break;
            case 1: av = a.code; bv = b.code; break;
            case 2: av = a.name; bv = b.name; break;
            case 3: av = categoryToText(a.category); bv = categoryToText(b.category); break;
            default: av = a.name;
        }

        return order == Qt::AscendingOrder
            ? av.localeAwareCompare(bv) < 0
            : av.localeAwareCompare(bv) > 0;
    });

    endResetModel();
}

QString DistrictsTableModel::regionNameFor(const QString& regionCode) const
{
    return m_regionNamesByCode.value(regionCode, "<unknown>");
}