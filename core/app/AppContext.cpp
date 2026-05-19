#include "core/app/AppContext.h"

// Class Application dependency container.

AppContext::AppContext(AppConfig config): m_config(std::move(config)) {}

const AppConfig& AppContext::config() const { return m_config; }