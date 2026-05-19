#pragma once
#include <QJsonObject>
#include "core/models/RealEstate.h"

inline QJsonObject realEstateToJson(const RealEstate& item) {

    QJsonObject obj;
    obj["id"] = item.id;
    obj["type"] = toString(item.type);
    obj["settlementCode"] = item.settlementCode;
    obj["address"] = item.address;
    obj["rooms"] = item.rooms;
    obj["area"] = item.area;
    obj["landArea"] = item.landArea;
    obj["description"] = item.description;

    return obj;

}

inline RealEstate realEstateFromJson(const QJsonObject& obj) {

    RealEstate item;
    item.id = obj.value("id").toInt();

    if (RealEstateType itemType{}; fromString(obj.value("type").toString(), itemType))
        item.type = itemType;

    item.settlementCode = obj.value("settlementCode").toString();
    item.address  = obj.value("address").toString();
    item.rooms = obj.value("rooms").toInt();
    item.area = obj.value("area").toDouble();
    item.landArea = obj.value("landArea").toDouble();
    item.description = obj.value("description").toString();

    return item;

}