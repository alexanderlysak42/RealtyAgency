#pragma once
#include <QVector>
#include "core/models/MatchResult.h"
#include "core/models/Offer.h"
#include "core/models/Demand.h"
#include "core/models/RealEstate.h"

class MatchingService {

public:

    // Підібрати пропозиції під конкретний запит покупця
    static QVector<MatchResult> findOffersForDemand(
        const Demand&             demand,
        const QVector<Offer>&     offers,
        const QVector<RealEstate>& realEstates
    );

    // Підібрати запити під конкретну пропозицію продавця
    static QVector<MatchResult> findDemandsForOffer(
        const Offer&              offer,
        const QVector<Demand>&    demands,
        const QVector<RealEstate>& realEstates
    );

    // Автоматизований пошук усіх взаємоприйнятних пар
    static QVector<MatchResult> findAllMatches(
        const QVector<Offer>&      offers,
        const QVector<Demand>&     demands,
        const QVector<RealEstate>& realEstates
    );

private:
    // Перевірити чи відповідає об'єкт нерухомості вимогам покупця
    static bool matches(const Demand& demand, const Offer& offer, const RealEstate& re);
};