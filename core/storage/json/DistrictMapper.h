#pragma once
#include <QJsonObject>
#include "core/models/District.h"

inline QJsonObject districtToJson(const District& item) {

    QJsonObject object;

    object["code"] = item.code;
    object["region_code"] = item.regionCode;
    object["name"] = item.name;
    object["category"] = item.category;

    return object;

}

inline District districtToObject(const QJsonObject& object) {

    District item;

    item.code = object.value("code").toString();
    item.regionCode = object.value("region_code").toString();
    item.name = object.value("name").toString();
    item.category = object.value("category").toString();

    return item;

}