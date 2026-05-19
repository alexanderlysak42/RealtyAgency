#include "core/storage/OffersRepository.h"
#include <algorithm>
#include <utility>
#include "core/storage/JsonParser.h"
#include "core/storage/json/OfferMapper.h"

OffersRepository::OffersRepository(AppConfig  config)
    : m_config(std::move(config)) {}

QVector<Offer> OffersRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.offersPath(), error);

    QVector<Offer> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;
        items.push_back(offerFromJson(v.toObject()));
    }
    return items;
}

bool OffersRepository::saveAll(const QVector<Offer>& items, QString* error) const {
    QJsonArray arr;

    for (const auto& it : items) {
        arr.append(offerToJson(it));
    }

    return JsonParser::writeArraySafe(m_config.offersPath(), arr, error);
}

int OffersRepository::nextId(QString* error) const {
    const auto items = all(error);
    int maxId = 0;
    for (const auto& it : items) {
        if (it.id > maxId) maxId = it.id;
    }
    return maxId + 1;
}

bool OffersRepository::add(Offer item, QString* error) const {
    auto items = all(error);

    if (item.id <= 0) {
        item.id = nextId(error);
    }

    if (!item.isValid()) {
        if (error) *error = "Пропозиція недійсна (перевірте місцезнаходження/адресу/параметри).";
        return false;
    }

    for (const auto& it : items) {
        if (it.id == item.id) {
            if (error) *error = "Пропозиція з таким ID вже існує: " + QString::number(item.id);
            return false;
        }
    }

    items.push_back(item);
    return saveAll(items, error);
}

bool OffersRepository::removeById(int id, QString* error) const {
    auto items = all(error);

    const qsizetype before = items.size();

    items.erase(std::ranges::remove_if(items, [id](const Offer& r){ return r.id == id; }).begin(),items.end());

    if (items.size() == before) {
        if (error) *error = "Пропозицію не знайдено: " + QString::number(id);
        return false;
    }

    return saveAll(items, error);
}

bool OffersRepository::exists(const int id, QString* error) const {
    for (const auto items = all(error); const auto& it : items) {
        if (it.id == id) return true;
    }
    return false;
}