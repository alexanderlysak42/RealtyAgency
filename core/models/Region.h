#pragma once
#include <QString>

// Define Region Entity

struct Region {

    QString code;
    QString name;
    QString category;

    [[nodiscard]] bool isValid() const {
        if (code.trimmed().isEmpty()) return false;
        if (name.trimmed().isEmpty()) return false;
        if (category.trimmed().isEmpty()) return false;
        return true;
    }

};