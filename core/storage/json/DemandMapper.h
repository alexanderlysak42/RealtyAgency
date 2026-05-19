#pragma once
#include <QJsonObject>
#include <QJsonArray>
#include "core/models/Demand.h"

inline QJsonObject demandToJson(const Demand& item) {

    QJsonObject obj;

    obj["id"] = item.id;
    obj["anyType"] = item.anyType;
    obj["type"] = toString(item.type);

    obj["minRooms"] = item.minRooms;
    obj["maxRooms"] = item.maxRooms;

    obj["minArea"] = item.minArea;
    obj["maxArea"] = item.maxArea;

    obj["maxPrice"] = item.maxPrice;

    obj["contactName"] = item.contactName;
    obj["contactPhone"] = item.contactPhone;
    obj["notes"] = item.notes;

    QJsonArray excluded;
    for (const QString& id : item.excludedSettlementIds) {
        excluded.append(id);
    }
    obj["excludedSettlementIds"] = excluded;

    return obj;

}

inline Demand demandFromJson(const QJsonObject& obj) {

    Demand item;

    item.id = obj.value("id").toInt();
    item.anyType = obj.value("anyType").toBool(true);

    if (RealEstateType type; !item.anyType && fromString(obj.value("type").toString(), type)) {
        item.type = type;
    }

    item.minRooms = obj.value("minRooms").toInt(0);
    item.maxRooms = obj.value("maxRooms").toInt(0);

    item.minArea = obj.value("minArea").toDouble(0.0);
    item.maxArea = obj.value("maxArea").toDouble(0.0);

    item.maxPrice = obj.value("maxPrice").toDouble(0.0);

    item.contactName = obj.value("contactName").toString();
    item.contactPhone = obj.value("contactPhone").toString();
    item.notes = obj.value("notes").toString();

    for (const QJsonArray excluded = obj.value("excludedSettlementIds").toArray(); const auto& v : excluded) {
        item.excludedSettlementIds.append(v.toString());
    }

    return item;

}