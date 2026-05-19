#pragma once
#include <QString>
#include <QList>
#include "core/models/enums/RealEstateType.h"

// Define Demand Entity

struct Demand {

    int id = 0;
    RealEstateType type = RealEstateType::Apartment;
    bool anyType = true;
    int minRooms = 0;
    int maxRooms = 0;
    double minArea = 0.0;
    double maxArea = 0.0;
    double maxPrice = 0.0;
    QList<QString> excludedSettlementIds;
    QString contactName;
    QString contactPhone;
    QString notes;

    [[nodiscard]] bool isValid() const {
        if (id <= 0) return false;
        if (contactName.trimmed().isEmpty()) return false;
        if (contactPhone.trimmed().isEmpty()) return false;
        const bool hasCriteria = maxPrice > 0.0 || minRooms > 0 || maxRooms > 0 || minArea > 0.0 || maxArea > 0.0 || !anyType;
        return hasCriteria;
    }
};