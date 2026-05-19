#include "core/services/MatchingService.h"

bool MatchingService::matches(const Demand& demand, const Offer& offer, const RealEstate& re)
{
    // Перевірка виключених населених пунктів
    if (demand.excludedSettlementIds.contains(re.settlementCode)) {
        return false;
    }

    // Тип нерухомості
    if (!demand.anyType && re.type != demand.type) {
        return false;
    }

    // Ціна — фінансові можливості покупця
    if (demand.maxPrice > 0.0 && offer.price > demand.maxPrice) {
        return false;
    }

    // Кількість кімнат (діапазон) - Для землі кімнати не перевіряємо
    if (re.type != RealEstateType::Land) {
        if (demand.minRooms > 0 && re.rooms < demand.minRooms) {
            return false;
        }
        if (demand.maxRooms > 0 && re.rooms > demand.maxRooms) {
            return false;
        }
    }

    // Площа (діапазон)
    const double area = (re.type == RealEstateType::Land) ? re.landArea : re.area;
    if (demand.minArea > 0.0 && area < demand.minArea) {
        return false;
    }
    if (demand.maxArea > 0.0 && area > demand.maxArea) {
        return false;
    }

    return true;
}

QVector<MatchResult> MatchingService::findOffersForDemand(
    const Demand&              demand,
    const QVector<Offer>&      offers,
    const QVector<RealEstate>& realEstates)
{
    QVector<MatchResult> results;

    for (const Offer& offer : offers) {
        // знайти об'єкт нерухомості для цієї пропозиції
        auto it = std::ranges::find_if(
            realEstates,
            [&](const RealEstate& re) {
                return re.id == offer.realEstateId;
        });

        if (it == realEstates.cend()) continue; // нерухомість не знайдена — пропускаємо

        if (matches(demand, offer, *it)) {
            results.push_back({ offer, demand, *it });
        }
    }

    return results;
}

QVector<MatchResult> MatchingService::findDemandsForOffer(
    const Offer&               offer,
    const QVector<Demand>&     demands,
    const QVector<RealEstate>& realEstates)
{
    QVector<MatchResult> results;

    // знайти об'єкт нерухомості один раз
    const auto it = std::ranges::find_if(
        realEstates,
        [&](const RealEstate& re) {
            return re.id == offer.realEstateId;
    });

    if (it == realEstates.cend()) return results; // нерухомість не знайдена

    const RealEstate& re = *it;

    for (const Demand& demand : demands) {
        if (matches(demand, offer, re)) {
            results.push_back({ offer, demand, re });
        }
    }

    return results;
}

QVector<MatchResult> MatchingService::findAllMatches(
    const QVector<Offer>&      offers,
    const QVector<Demand>&     demands,
    const QVector<RealEstate>& realEstates)
{
    QVector<MatchResult> results;

    for (const Demand& demand : demands) {
        const QVector<MatchResult> found = findOffersForDemand(demand, offers, realEstates);
        results.append(found);
    }

    return results;
}