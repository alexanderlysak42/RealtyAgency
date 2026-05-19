#pragma once
#include <QString>

// Define Settlement Entity

struct Settlement {

    QString code;
    QString regionCode;
    QString districtCode;
    QString territorialCommunityCode;
    QString name;
    QString category;

    [[nodiscard]] bool isValid() const {
        if (code.trimmed().isEmpty()) return false;
        if (regionCode.trimmed().isEmpty()) return false;
        if (districtCode.trimmed().isEmpty()) return false;
        if (territorialCommunityCode.trimmed().isEmpty()) return false;
        if (name.trimmed().isEmpty()) return false;
        if (category.trimmed().isEmpty()) return false;
        return true;
    }

};