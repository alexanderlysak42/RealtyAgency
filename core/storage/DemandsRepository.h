#pragma once
#include <QVector>
#include <QString>

#include "core/app/AppConfig.h"
#include "core/models/Demand.h"

class DemandsRepository {
public:
    explicit DemandsRepository(AppConfig  config);

    QVector<Demand> all(QString* error = nullptr) const;
    bool saveAll(const QVector<Demand>& items, QString* error = nullptr) const;

    int nextId(QString* error = nullptr) const;

    bool add(Demand item, QString* error = nullptr) const;
    bool removeById(int id, QString* error = nullptr) const;

    bool exists(int id, QString* error = nullptr) const;

private:
    AppConfig m_config;
};