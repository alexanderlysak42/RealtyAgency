#pragma once
#include "core/models/enums/RealEstateType.h"

// Define Offer Entity

struct Offer {

    int id = 0;
    int realEstateId = 0;
    double price = 0.0;
    QString contactName;
    QString contactPhone;
    QString notes;

    [[nodiscard]] bool isValid() const {
        if (id <= 0) return false;
        if (realEstateId <= 0) return false;
        if (price <= 0.0) return false;
        if (contactName.trimmed().isEmpty()) return false;
        if (contactPhone.trimmed().isEmpty()) return false;
        return true;
    }
};