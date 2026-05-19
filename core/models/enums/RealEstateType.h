#pragma once
#include <QString>

enum class RealEstateType {
    Apartment,
    House,
    Land
};

inline QString toString(RealEstateType type) {
    switch (type) {
        case RealEstateType::Apartment:
            return "apartment";
        case RealEstateType::House:
            return "house";
        case RealEstateType::Land:
            return "land";
    }
    return "apartment";
}

inline bool fromString(const QString& s, RealEstateType& out) {
    const QString v = s.trimmed().toLower();
    if (v == "apartment") {
        out = RealEstateType::Apartment;
        return true;
    }
    if (v == "house") {
        out = RealEstateType::House;
        return true;
    }
    if (v == "land") {
        out = RealEstateType::Land;
        return true;
    }
    return false;
}