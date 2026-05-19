#pragma once
#include <QString>

// Define District Entity

struct District {
    QString code;
    QString regionCode;
    QString name;
    QString category;

    [[nodiscard]] bool isValid() const {
        if (code.trimmed().isEmpty()) return false;
        if (regionCode.trimmed().isEmpty()) return false;
        if (name.trimmed().isEmpty()) return false;
        if (category.trimmed().isEmpty()) return false;
        return true;
    }
};