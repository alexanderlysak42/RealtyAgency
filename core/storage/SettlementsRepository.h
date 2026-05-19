#pragma once

#include <QVector>

#include "core/app/AppConfig.h"
#include "core/models/Settlement.h"

class SettlementsRepository {
public:
    explicit SettlementsRepository(AppConfig config);

    [[nodiscard]] QVector<Settlement> all(QString* error = nullptr) const;

private:
    AppConfig m_config;
};