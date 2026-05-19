#include "core/storage/SettlementsRepository.h"

#include <utility>

#include "core/app/AppConfig.h"
#include "core/storage/JsonParser.h"
#include "core/storage/json/SettlementMapper.h"

struct TerritorialCommunity;

SettlementsRepository::SettlementsRepository(AppConfig config): m_config(std::move(config)) {}

QVector<Settlement> SettlementsRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.settlementsPath(), error);

    QVector<Settlement> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;

        Settlement item = settlementToObject(v.toObject());
        if (!item.isValid()) continue;

        items.push_back(item);
    }

    return items;
}