#pragma once
#include <QJsonObject>
#include "core/models/Settlement.h"


inline QJsonObject settlementToJson(const Settlement& item) {

    QJsonObject object;

    object["code"] = item.code;
    object["region_code"] = item.regionCode;
    object["district_code"] = item.districtCode;
    object["territorial_community_code"] = item.territorialCommunityCode;
    object["name"] = item.name;
    object["category"] = item.category;

    return object;

}

inline Settlement settlementToObject(const QJsonObject& object) {

    Settlement item;

    item.code = object.value("code").toString();
    item.regionCode = object.value("region_code").toString();
    item.districtCode = object.value("district_code").toString();
    item.territorialCommunityCode = object.value("territorial_community_code").toString();
    item.name = object.value("name").toString();
    item.category = object.value("category").toString();

    return item;

}