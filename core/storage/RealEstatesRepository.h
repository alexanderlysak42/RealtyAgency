#pragma once
#include <QVector>
#include <QString>

#include "core/app/AppConfig.h"
#include "core/models/RealEstate.h"

class RealEstatesRepository {
public:
    explicit RealEstatesRepository(AppConfig  config);

    QVector<RealEstate> all(QString* error = nullptr) const;
    bool saveAll(const QVector<RealEstate>& items, QString* error = nullptr) const;

    int nextId(QString* error = nullptr) const;

    bool add(RealEstate item, QString* error = nullptr) const;
    bool removeById(int id, QString* error = nullptr) const;

    bool exists(int id, QString* error = nullptr) const;

private:
    AppConfig m_config;
};