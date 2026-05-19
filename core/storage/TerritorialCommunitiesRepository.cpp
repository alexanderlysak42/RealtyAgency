#include "core/storage/TerritorialCommunitiesRepository.h"

#include <utility>

#include "core/app/AppConfig.h"
#include "core/storage/JsonParser.h"
#include "core/storage/json/TerritorialCommunityMapper.h"

struct TerritorialCommunity;

TerritorialCommunitiesRepository::TerritorialCommunitiesRepository(AppConfig config): m_config(std::move(config)) {}

QVector<TerritorialCommunity> TerritorialCommunitiesRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.territorialCommunitiesPath(), error);

    QVector<TerritorialCommunity> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;

        TerritorialCommunity item = territorialCommunityToObject(v.toObject());
        if (!item.isValid()) continue;

        items.push_back(item);
    }

    return items;
}