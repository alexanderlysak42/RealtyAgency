#pragma once
#include <QString>

class AppConfig {
public:

    // Construct - explicit: Prevent the compiler from automatically creating object
    explicit AppConfig(QString dataDir);

    // [[nodiscard]] - Prevents ignoring the return method's value

    // Get path to data dir
    [[nodiscard]] QString dataDir() const;

    // Get Full path to regions.json
    [[nodiscard]] QString regionsPath() const;

    // Get Full path to districts.json
    [[nodiscard]] QString districtsPath() const;

    // Get Full path to territorial_communities.json
    [[nodiscard]] QString territorialCommunitiesPath() const;

    // Get Full path to settlements.json
    [[nodiscard]] QString settlementsPath() const;

    // Get Full path to real_estates.json
    [[nodiscard]] QString realEstatesPath() const;

    // Get Full path to offers.json
    [[nodiscard]] QString offersPath() const;

    // Get Full path to demands.json
    [[nodiscard]] QString demandsPath() const;

private:
    QString m_dataDir;
};