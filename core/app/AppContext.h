#pragma once
#include "core/app/AppConfig.h"

class AppContext {
public:
    explicit AppContext(AppConfig config);
    [[nodiscard]] const AppConfig& config() const;

private:
    AppConfig m_config;
};