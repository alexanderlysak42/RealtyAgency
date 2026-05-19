cmake_minimum_required(VERSION 4.1)
project(RealtyAgency VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# ---- Core library (NO ui_* FILES HERE) ----
add_library(ra_core STATIC
        core/app/AppConfig.h
        core/app/AppConfig.cpp
        core/app/AppContext.h
        core/app/AppContext.cpp

        core/models/Region.h
        core/models/District.h
        core/models/TerritorialCommunity.h
        core/models/Settlement.h
        core/models/enums/RealEstateType.h
        core/models/RealEstate.h
        core/models/Offer.h
        core/models/Demand.h
        core/models/MatchResult.h

        core/storage/json/RegionMapper.h
        core/storage/json/DistrictMapper.h
        core/storage/json/TerritorialCommunityMapper.h
        core/storage/json/SettlementMapper.h
        core/storage/json/RealEstateMapper.h
        core/storage/json/OfferMapper.h
        core/storage/json/DemandMapper.h

        core/storage/JsonParser.h
        core/storage/JsonParser.cpp

        core/storage/RegionsRepository.h
        core/storage/RegionsRepository.cpp

        core/storage/DistrictsRepository.h
        core/storage/DistrictsRepository.cpp

        core/storage/TerritorialCommunitiesRepository.h
        core/storage/TerritorialCommunitiesRepository.cpp

        core/storage/RealEstatesRepository.h
        core/storage/RealEstatesRepository.cpp

        core/storage/SettlementsRepository.h
        core/storage/SettlementsRepository.cpp

        core/storage/OffersRepository.h
        core/storage/OffersRepository.cpp

        core/storage/DemandsRepository.h
        core/storage/DemandsRepository.cpp

        core/services/MatchingService.h
        core/services/MatchingService.cpp


)

target_include_directories(ra_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ra_core PUBLIC Qt6::Core)

# ---- GUI executable ----
add_executable(RealtyAgencyGui
        ui_gui/main_gui.cpp
        ui_gui/MainWindow.h
        ui_gui/MainWindow.cpp

        ui_gui/regions/RegionsTableModel.h
        ui_gui/regions/RegionsTableModel.cpp
        ui_gui/regions/RegionsWidget.cpp
        ui_gui/regions/RegionsWidget.h

        ui_gui/districts/DistrictsTableModel.h
        ui_gui/districts/DistrictsTableModel.cpp
        ui_gui/districts/DistrictsWidget.cpp
        ui_gui/districts/DistrictsWidget.h

        ui_gui/territorialCommunities/TerritorialCommunitiesTableModel.h
        ui_gui/territorialCommunities/TerritorialCommunitiesTableModel.cpp
        ui_gui/territorialCommunities/TerritorialCommunitiesWidget.h
        ui_gui/territorialCommunities/TerritorialCommunitiesWidget.cpp

        ui_gui/settlements/SettlementsTableModel.h
        ui_gui/settlements/SettlementsTableModel.cpp
        ui_gui/settlements/SettlementsWidget.h
        ui_gui/settlements/SettlementsWidget.cpp

        ui_gui/common/PaddedItemDelegate.h
        ui_gui/common/DistrictRealEstatesLinkDelegate.h
        ui_gui/common/RegionRealEstatesLinkDelegate.h
        ui_gui/common/TerritorialCommunityRealEstatesLinkDelegate.h
        ui_gui/common/SettlementRealEstatesLinkDelegate.h

        ui_gui/realEstates/RealEstatesTableModel.h
        ui_gui/realEstates/RealEstatesTableModel.cpp
        ui_gui/realEstates/RealEstatesWidget.h
        ui_gui/realEstates/RealEstatesWidget.cpp

        ui_gui/offers/OffersTableModel.h
        ui_gui/offers/OffersTableModel.cpp
        ui_gui/offers/OffersWidget.h
        ui_gui/offers/OffersWidget.cpp

        ui_gui/demands/DemandsTableModel.h
        ui_gui/demands/DemandsTableModel.cpp
        ui_gui/demands/DemandsWidget.h
        ui_gui/demands/DemandsWidget.cpp
        ui_gui/demands/CreateDemandDialog.h
        ui_gui/demands/CreateDemandDialog.cpp

        ui_gui/matches/MatchesTableModel.h
        ui_gui/matches/MatchesTableModel.cpp
        ui_gui/matches/MatchesWidget.h
        ui_gui/matches/MatchesWidget.cpp

        ui_gui/realEstates/CreateRealEstateDialog.h
        ui_gui/realEstates/CreateRealEstateDialog.cpp

        ui_gui/offers/CreateOfferDialog.h
        ui_gui/offers/CreateOfferDialog.cpp
        ui_gui/offers/CreateOfferDialog.h
        ui_gui/offers/CreateOfferDialog.cpp

)

target_link_libraries(RealtyAgencyGui PRIVATE ra_core Qt6::Core Qt6::Widgets)

# ---- Copy data for both executables ----
function(copy_data target_name)
    add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/data
            $<TARGET_FILE_DIR:${target_name}>/data
    )
endfunction()

copy_data(RealtyAgencyGui)

# Data source - https://data.gov.ua/dataset/43c2a113-a032-4c8a-a409-3b5e1660bb38