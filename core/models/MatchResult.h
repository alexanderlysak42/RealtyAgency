#pragma once
#include "core/models/Offer.h"
#include "core/models/Demand.h"
#include "core/models/RealEstate.h"

// Define MatchResult Entity

struct MatchResult {

    Offer offer;
    Demand demand;
    RealEstate realEstate;

};