#pragma once

#include <QtWidgets/QWidget>

class DistrictsRepository;
class RegionsRepository;

class QTableView;
class QPushButton;
class DistrictsTableModel;

class DistrictsWidget : public QWidget {
    Q_OBJECT

public:
    explicit DistrictsWidget(
        const DistrictsRepository& districtsRepo,
        const RegionsRepository& regionsRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();

private:
    const DistrictsRepository& m_districtsRepo;
    const RegionsRepository& m_regionsRepo;

    QTableView* m_table = nullptr;
    QPushButton* m_refreshBtn = nullptr;
    DistrictsTableModel* m_model = nullptr;
};