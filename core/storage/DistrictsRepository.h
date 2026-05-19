#pragma once

#include <QVector>

#include "core/app/AppConfig.h"
#include "core/models/District.h"

class DistrictsRepository {
public:
    explicit DistrictsRepository(AppConfig config);

    [[nodiscard]] QVector<District> all(QString* error = nullptr) const;

private:
    AppConfig m_config;
};