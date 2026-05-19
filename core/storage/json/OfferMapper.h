#pragma once
#include <QJsonObject>
#include "core/models/Offer.h"

inline QJsonObject offerToJson(const Offer& item) {

    QJsonObject obj;
    obj["id"] = item.id;

    obj["real_estate_id"] = item.realEstateId;
    obj["price"] = item.price;
    obj["contact_name"] = item.contactName;
    obj["contact_phone"] = item.contactPhone;
    obj["notes"] = item.notes;

    return obj;

}

inline Offer offerFromJson(const QJsonObject& obj) {

    Offer item;

    item.id = obj.value("id").toInt();
    item.realEstateId = obj.value("real_estate_id").toInt();
    item.price = obj.value("price").toDouble();
    item.contactName = obj.value("contact_name").toString();
    item.contactPhone = obj.value("contact_phone").toString();
    item.notes = obj.value("notes").toString();

    return item;

}