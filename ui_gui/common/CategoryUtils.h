#pragma once

#include <QString>

inline QString categoryToText(const QString& category)
{
    if (category.isEmpty()) return category;

    switch (category[0].toLatin1()) {
        case 'O': return category + "АРК, області";
        case 'K': return "міста, що мають спеціальний статус";
        case 'P': return "райони";
        case 'H': return "територіальні громади";
        case 'M': return "міста";
        case 'T': return "селища міського типу";
        case 'C': return "села";
        case 'X': return "селища";
        case 'B': return "райони в містах";
        default:  return category;
    }
}