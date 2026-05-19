#pragma once
#include <QVector>
#include <QString>

#include "core/app/AppConfig.h"
#include "core/models/Offer.h"

class OffersRepository {
public:
    explicit OffersRepository(AppConfig  config);

    QVector<Offer> all(QString* error = nullptr) const;
    bool saveAll(const QVector<Offer>& items, QString* error = nullptr) const;

    int nextId(QString* error = nullptr) const;

    bool add(Offer item, QString* error = nullptr) const;
    bool removeById(int id, QString* error = nullptr) const;

    bool exists(int id, QString* error = nullptr) const;

private:
    AppConfig m_config;
};