#pragma once

#include <QtWidgets/QWidget>

class TerritorialCommunitiesRepository;
class RegionsRepository;
class DistrictsRepository;

class QTableView;
class QPushButton;
class TerritorialCommunitiesTableModel;

class TerritorialCommunitiesWidget : public QWidget {
    Q_OBJECT

public:
    explicit TerritorialCommunitiesWidget(
        const TerritorialCommunitiesRepository& territorialCommunitiesRepo,
        const RegionsRepository& regionsRepo,
        const DistrictsRepository& districtsRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();

private:
    const TerritorialCommunitiesRepository& m_territorialCommunitiesRepo;
    const RegionsRepository& m_regionsRepo;
    const DistrictsRepository& m_districtsRepo;


    QTableView* m_table = nullptr;
    QPushButton* m_refreshBtn = nullptr;
    TerritorialCommunitiesTableModel* m_model = nullptr;
};