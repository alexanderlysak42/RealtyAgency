#pragma once
#include <QVector>
#include <QString>

#include "core/app/AppConfig.h"
#include "core/models/Region.h"

class RegionsRepository {
public:
    explicit RegionsRepository(AppConfig config);

    [[nodiscard]] QVector<Region> all(QString* error = nullptr) const;

private:
    AppConfig m_config;
};