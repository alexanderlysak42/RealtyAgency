#include "core/app/AppConfig.h"
#include <QDir>

// Class for keep Application config

// Constructor with initialization via an init list (without copy string dataDir - move)
AppConfig::AppConfig(QString dataDir): m_dataDir(std::move(dataDir)) {}

QString AppConfig::dataDir() const { return m_dataDir; }

QString AppConfig::regionsPath() const {
    return QDir(m_dataDir).filePath("regions.json");
}

QString AppConfig::districtsPath() const {
    return QDir(m_dataDir).filePath("districts.json");
}

QString AppConfig::territorialCommunitiesPath() const {
    return QDir(m_dataDir).filePath("territorial_communities.json");
}

QString AppConfig::settlementsPath() const {
    return QDir(m_dataDir).filePath("settlements.json");
}

QString AppConfig::realEstatesPath() const {
    return QDir(m_dataDir).filePath("real_estates.json");
}

QString AppConfig::offersPath() const {
    return QDir(m_dataDir).filePath("offers.json");
}

QString AppConfig::demandsPath() const {
    return QDir(m_dataDir).filePath("demands.json");
}