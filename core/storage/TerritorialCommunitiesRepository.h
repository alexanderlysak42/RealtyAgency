#pragma once

#include <QVector>

#include "core/app/AppConfig.h"
#include "core/models/TerritorialCommunity.h"

class TerritorialCommunitiesRepository {
public:
    explicit TerritorialCommunitiesRepository(AppConfig config);

    [[nodiscard]] QVector<TerritorialCommunity> all(QString* error = nullptr) const;

private:
    AppConfig m_config;
};