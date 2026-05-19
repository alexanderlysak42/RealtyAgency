#pragma once
#include <QJsonObject>
#include "core/models/Region.h"


inline QJsonObject regionToJson(const Region& item) {

    QJsonObject object;

    object["code"] = item.code;
    object["name"] = item.name;
    object["category"] = item.category;

    return object;

}

inline Region regionToObject(const QJsonObject& object) {

    Region item;

    item.code = object.value("code").toString();
    item.name = object.value("name").toString();
    item.category = object.value("category").toString();

    return item;

}