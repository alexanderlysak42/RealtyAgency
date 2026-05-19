#pragma once
#include <QString>

// Define TerritorialCommunity Entity

struct TerritorialCommunity {

    QString code;
    QString regionCode;
    QString districtCode;
    QString name;
    QString category;

    [[nodiscard]] bool isValid() const {
        if (code.trimmed().isEmpty()) return false;
        if (regionCode.trimmed().isEmpty()) return false;
        if (districtCode.trimmed().isEmpty()) return false;
        if (name.trimmed().isEmpty()) return false;
        if (category.trimmed().isEmpty()) return false;
        return true;
    }

};