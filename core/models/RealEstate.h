#pragma once
#include <QString>
#include "core/models/enums/RealEstateType.h"

// Define RealEstate Entity

struct RealEstate {

    int id = 0;
    RealEstateType type = RealEstateType::Apartment;
    QString settlementCode;
    QString address;
    int rooms = 0;
    double area = 0.0;
    double landArea = 0.0;
    QString description;

    [[nodiscard]] bool isValid() const {
        if (id <= 0) return false;
        if (settlementCode.trimmed().isEmpty()) return false;
        if (address.trimmed().isEmpty()) return false;
        if (type == RealEstateType::Land) {
            return landArea > 0.0;
        }
        return rooms > 0 && area > 0.0;
    }
};