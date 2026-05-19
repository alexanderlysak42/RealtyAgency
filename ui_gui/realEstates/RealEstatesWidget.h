#pragma once

#include <QtWidgets/QWidget>

class RealEstatesRepository;
class SettlementsRepository;
class RegionsRepository;
class DistrictsRepository;
class TerritorialCommunitiesRepository;
class RealEstatesTableModel;

class QTableView;
class QPushButton;

class RealEstatesWidget : public QWidget {
    Q_OBJECT

public:
    explicit RealEstatesWidget(
        const RealEstatesRepository&          realEstatesRepo,
        const SettlementsRepository&          settlementsRepo,
        const RegionsRepository&              regionsRepo,
        const DistrictsRepository&            districtsRepo,
        const TerritorialCommunitiesRepository& communitiesRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();
    void onCreate();
    void onDelete();

private:
    const RealEstatesRepository&          m_realEstatesRepo;
    const SettlementsRepository&          m_settlementsRepo;
    const RegionsRepository&              m_regionsRepo;
    const DistrictsRepository&            m_districtsRepo;
    const TerritorialCommunitiesRepository& m_communitiesRepo;

    QTableView*            m_table      = nullptr;
    QPushButton*           m_refreshBtn = nullptr;
    QPushButton*           m_createBtn  = nullptr;
    QPushButton*           m_deleteBtn  = nullptr;
    RealEstatesTableModel* m_model      = nullptr;
};