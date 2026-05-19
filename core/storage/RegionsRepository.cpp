#include "core/storage/RegionsRepository.h"

#include <utility>

#include "core/storage/JsonParser.h"
#include "core/storage/json/RegionMapper.h"

RegionsRepository::RegionsRepository(AppConfig config): m_config(std::move(config)) {}

QVector<Region> RegionsRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.regionsPath(), error);

    QVector<Region> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;

        Region item = regionToObject(v.toObject());
        if (!item.isValid()) continue;

        items.push_back(item);
    }

    return items;
}