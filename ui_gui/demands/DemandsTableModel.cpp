#include "DemandsTableModel.h"
#include "core/models/enums/RealEstateType.h"

static QString typeToText(const Demand& d)
{
    if (d.anyType) return "Будь-який";
    switch (d.type) {
        case RealEstateType::Apartment: return "Квартира";
        case RealEstateType::House:     return "Будинок";
        case RealEstateType::Land:      return "Земля";
    }
    return {};
}

static QString roomsToText(int minR, int maxR)
{
    if (minR == 0 && maxR == 0) return "Будь-яка";
    if (minR > 0 && maxR > 0)   return QString("%1 – %2").arg(minR).arg(maxR);
    if (minR > 0)                return QString("від %1").arg(minR);
    return QString("до %1").arg(maxR);
}

static QString areaToText(double minA, double maxA)
{
    if (minA == 0.0 && maxA == 0.0) return "Будь-яка";
    if (minA > 0.0 && maxA > 0.0)   return QString("%1 – %2 м²").arg(minA, 0, 'f', 0).arg(maxA, 0, 'f', 0);
    if (minA > 0.0)                  return QString("від %1 м²").arg(minA, 0, 'f', 0);
    return QString("до %1 м²").arg(maxA, 0, 'f', 0);
}

static QString priceToText(double maxPrice)
{
    if (maxPrice == 0.0) return "Будь-яка";
    return QString("до %1 грн").arg(maxPrice, 0, 'f', 0);
}

// ─────────────────────────────────────────────────────────────────────────────

DemandsTableModel::DemandsTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{}

void DemandsTableModel::setDemands(QVector<Demand> demands)
{
    beginResetModel();
    m_demands = std::move(demands);
    endResetModel();
}

int DemandsTableModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return static_cast<int>(m_demands.size());
}

int DemandsTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) return 0;
    return 7; // Тип, Кімнати, Площа, Макс. ціна, Контакт, Телефон, Примітки
}

QVariant DemandsTableModel::headerData(const int section, const Qt::Orientation orientation, const int role) const
{
    if (role != Qt::DisplayRole) return {};
    if (orientation != Qt::Horizontal) return section + 1;

    switch (section) {
        case 0: return "Тип";
        case 1: return "Кімнати";
        case 2: return "Площа";
        case 3: return "Макс. ціна";
        case 4: return "Контакт";
        case 5: return "Телефон";
        case 6: return "Примітки";
        default: return {};
    }
}

QVariant DemandsTableModel::data(const QModelIndex& index, const int role) const
{
    if (!index.isValid()) return {};
    if (role != Qt::DisplayRole) return {};

    const Demand& d = m_demands.at(index.row());

    switch (index.column()) {
        case 0: return typeToText(d);
        case 1: return roomsToText(d.minRooms, d.maxRooms);
        case 2: return areaToText(d.minArea, d.maxArea);
        case 3: return priceToText(d.maxPrice);
        case 4: return d.contactName;
        case 5: return d.contactPhone;
        case 6: return d.notes;
        default: return {};
    }
}

void DemandsTableModel::sort(const int column, const Qt::SortOrder order)
{
    beginResetModel();

    std::ranges::sort(m_demands, [&](const Demand& a, const Demand& b) {
        QString av;
        QString bv;

        switch (column) {
            case 0: av = typeToText(a);                         bv = typeToText(b);                         break;
            case 1: av = roomsToText(a.minRooms, a.maxRooms);   bv = roomsToText(b.minRooms, b.maxRooms);   break;
            case 2: av = areaToText(a.minArea, a.maxArea);      bv = areaToText(b.minArea, b.maxArea);      break;
            case 3: av = QString::number(a.maxPrice);            bv = QString::number(b.maxPrice);            break;
            case 4: av = a.contactName;                          bv = b.contactName;                          break;
            case 5: av = a.contactPhone;                         bv = b.contactPhone;                         break;
            case 6: av = a.notes;                                bv = b.notes;                                break;
            default: av = a.contactName;                         bv = b.contactName;                          break;
        }

        return order == Qt::AscendingOrder
            ? av.localeAwareCompare(bv) < 0
            : av.localeAwareCompare(bv) > 0;
    });

    endResetModel();
}