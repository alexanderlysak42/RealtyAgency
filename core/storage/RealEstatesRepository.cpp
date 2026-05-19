#include "core/storage/RealEstatesRepository.h"
#include <algorithm>
#include <utility>
#include "core/storage/JsonParser.h"
#include "core/storage/json/RealEstateMapper.h"

RealEstatesRepository::RealEstatesRepository(AppConfig  config)
    : m_config(std::move(config)) {}

QVector<RealEstate> RealEstatesRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.realEstatesPath(), error);

    QVector<RealEstate> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;
        items.push_back(realEstateFromJson(v.toObject()));
    }
    return items;
}

bool RealEstatesRepository::saveAll(const QVector<RealEstate>& items, QString* error) const {
    QJsonArray arr;

    for (const auto& it : items) {
        arr.append(realEstateToJson(it));
    }

    return JsonParser::writeArraySafe(m_config.realEstatesPath(), arr, error);
}

int RealEstatesRepository::nextId(QString* error) const {
    const auto items = all(error);
    int maxId = 0;
    for (const auto& it : items) {
        if (it.id > maxId) maxId = it.id;
    }
    return maxId + 1;
}

bool RealEstatesRepository::add(RealEstate item, QString* error) const {
    auto items = all(error);

    if (item.id <= 0) {
        item.id = nextId(error);
    }

    if (!item.isValid()) {
        if (error) *error = "Некоректні значення RealEstate (перевірте місцезнаходження/адресу/параметри).";
        return false;
    }

    for (const auto& it : items) {
        if (it.id == item.id) {
            if (error) *error = "RealEstate з таким ідентифікатором вже існує: " + QString::number(item.id);
            return false;
        }
    }

    items.push_back(item);
    return saveAll(items, error);
}

bool RealEstatesRepository::removeById(int id, QString* error) const {
    auto items = all(error);

    const qsizetype before = items.size();

    items.erase(std::ranges::remove_if(items,[id](const RealEstate& r){ return r.id == id; }).begin(), items.end());

    if (items.size() == before) {
        if (error) *error = "RealEstate не знайдено: " + QString::number(id);
        return false;
    }

    return saveAll(items, error);
}

bool RealEstatesRepository::exists(const int id, QString* error) const {
    for (const auto items = all(error); const auto& it : items) {
        if (it.id == id) return true;
    }
    return false;
}