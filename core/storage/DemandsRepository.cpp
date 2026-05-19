#include "core/storage/DemandsRepository.h"
#include <algorithm>
#include <utility>
#include "core/storage/JsonParser.h"
#include "core/storage/json/DemandMapper.h"

DemandsRepository::DemandsRepository(AppConfig  config): m_config(std::move(config)) {}

QVector<Demand> DemandsRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.demandsPath(), error);

    QVector<Demand> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;
        items.push_back(demandFromJson(v.toObject()));
    }
    return items;
}

bool DemandsRepository::saveAll(const QVector<Demand>& items, QString* error) const {
    QJsonArray arr;

    for (const auto& it : items) {
        arr.append(demandToJson(it));
    }

    return JsonParser::writeArraySafe(m_config.demandsPath(), arr, error);
}

int DemandsRepository::nextId(QString* error) const {
    const auto items = all(error);
    int maxId = 0;
    for (const auto& it : items) {
        if (it.id > maxId) maxId = it.id;
    }
    return maxId + 1;
}

bool DemandsRepository::add(Demand item, QString* error) const {
    auto items = all(error);

    if (item.id <= 0) {
        item.id = nextId(error);
    }

    if (!item.isValid()) {
        if (error) *error = "Запит недійсний (перевірте місцезнаходження/адресу/параметри).";
        return false;
    }

    for (const auto& it : items) {
        if (it.id == item.id) {
            if (error) *error = "Запит з таким ID вже існує: " + QString::number(item.id);
            return false;
        }
    }

    items.push_back(item);
    return saveAll(items, error);
}

bool DemandsRepository::removeById(int id, QString* error) const {
    auto items = all(error);

    const qsizetype before = items.size();

    items.erase(std::ranges::remove_if(items,[id](const Demand& r){ return r.id == id; }).begin(),items.end());

    if (items.size() == before) {
        if (error) *error = "Запит не знайдено: " + QString::number(id);
        return false;
    }

    return saveAll(items, error);
}

bool DemandsRepository::exists(const int id, QString* error) const {
    for (const auto items = all(error); const auto& it : items) {
        if (it.id == id) return true;
    }
    return false;
}