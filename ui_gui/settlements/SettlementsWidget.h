#pragma once

#include <QtWidgets/QWidget>

class SettlementsRepository;
class RegionsRepository;
class DistrictsRepository;
class TerritorialCommunitiesRepository;

class QTableView;
class QPushButton;
class SettlementsTableModel;

class SettlementsWidget : public QWidget {
    Q_OBJECT

public:
    explicit SettlementsWidget(
        const SettlementsRepository& settlementsRepo,
        const RegionsRepository& regionsRepo,
        const DistrictsRepository& districtsRepo,
        const TerritorialCommunitiesRepository& territorialCommunitiesRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();

private:
    const SettlementsRepository& m_settlementsRepo;

    const RegionsRepository& m_regionsRepo;
    const DistrictsRepository& m_districtsRepo;
    const TerritorialCommunitiesRepository& m_territorialCommunitiesRepo;


    QTableView* m_table = nullptr;
    QPushButton* m_refreshBtn = nullptr;
    SettlementsTableModel* m_model = nullptr;
};