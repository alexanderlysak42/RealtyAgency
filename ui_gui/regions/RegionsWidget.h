#pragma once

#include <QWidget>

class RealEstatesRepository;
class SettlementsRepository;
class RegionsRepository;
class QTableView;
class QPushButton;
class RegionsTableModel;

class RegionsWidget : public QWidget {
    Q_OBJECT
public:
    explicit RegionsWidget(
        const RegionsRepository& regionsRepository,
        const SettlementsRepository& settlementsRepository,
        const RealEstatesRepository& realEstatesRepository,
        QWidget* parent = nullptr
    );

private slots:
    void reload();

private:
    const RegionsRepository& regionsRepo;
    const SettlementsRepository& settlementsRepo;
    const RealEstatesRepository& realEstatesRepo;

    QTableView* regionsTable = nullptr;
    QPushButton* refreshDataButton = nullptr;
    RegionsTableModel* regionsTableModel = nullptr;
};