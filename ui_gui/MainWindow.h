#pragma once

#include <QMainWindow>

class QListWidget;
class QStackedWidget;

class RegionsRepository;
class DistrictsRepository;
class TerritorialCommunitiesRepository;
class SettlementsRepository;
class RealEstatesRepository;
class DemandsRepository;
class OffersRepository;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(
        const RegionsRepository& regionsRepo,
        const DistrictsRepository& districtsRepo,
        const TerritorialCommunitiesRepository& territorialCommunitiesRepo,
        const SettlementsRepository& settlementsRepo,
        const RealEstatesRepository& realEstatesRepo,
        const OffersRepository& offersRepo,
        const DemandsRepository& demandsRepo,
        QWidget* parent = nullptr
    );

private:
    void setupUi();
    static QWidget* makePage(const QString& title, QWidget* parent);

private:
    QListWidget*    m_menu  = nullptr;
    QStackedWidget* m_stack = nullptr;

    const RegionsRepository&               m_regionsRepo;
    const DistrictsRepository&             m_districtsRepo;
    const TerritorialCommunitiesRepository& m_territorialCommunitiesRepo;
    const SettlementsRepository&           m_settlementsRepo;
    const RealEstatesRepository&           m_realEstatesRepo;
    const OffersRepository&                m_offersRepo;
    const DemandsRepository&               m_demandsRepo;
};