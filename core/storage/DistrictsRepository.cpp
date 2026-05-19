#include "core/storage/DistrictsRepository.h"

#include <utility>

#include "core/app/AppConfig.h"
#include "core/storage/JsonParser.h"
#include "core/storage/json/DistrictMapper.h"

DistrictsRepository::DistrictsRepository(AppConfig config): m_config(std::move(config)) {}

QVector<District> DistrictsRepository::all(QString* error) const {
    const QJsonArray arr = JsonParser::readArray(m_config.districtsPath(), error);

    QVector<District> items;
    items.reserve(arr.size());

    for (const auto& v : arr) {
        if (!v.isObject()) continue;

        District item = districtToObject(v.toObject());
        if (!item.isValid()) continue;

        items.push_back(item);
    }

    return items;
}