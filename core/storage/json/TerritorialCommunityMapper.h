#pragma once
#include <QJsonObject>
#include "core/models/TerritorialCommunity.h"

inline QJsonObject territorialCommunityToJson(const TerritorialCommunity& item) {

    QJsonObject object;

    object["code"] = item.code;
    object["region_code"] = item.regionCode;
    object["district_code"] = item.districtCode;
    object["name"] = item.name;
    object["category"] = item.category;

    return object;

}

inline TerritorialCommunity territorialCommunityToObject(const QJsonObject& object) {

    TerritorialCommunity item;

    item.code = object.value("code").toString();
    item.regionCode = object.value("region_code").toString();
    item.districtCode = object.value("district_code").toString();
    item.name = object.value("name").toString();
    item.category = object.value("category").toString();

    return item;

}