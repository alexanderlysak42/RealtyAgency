#include "RegionsWidget.h"

#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>

#include "core/storage/RegionsRepository.h"
#include "core/storage/SettlementsRepository.h"
#include "core/storage/RealEstatesRepository.h"

#include "ui_gui/regions/RegionsTableModel.h"
#include "ui_gui/common/PaddedItemDelegate.h"
#include "ui_gui/common/RegionRealEstatesLinkDelegate.h"

RegionsWidget::RegionsWidget(
    const RegionsRepository& regionsRepository,
    const SettlementsRepository& settlementsRepository,
    const RealEstatesRepository& realEstatesRepository,
    QWidget* parent
    ): QWidget(parent), regionsRepo(regionsRepository), settlementsRepo(settlementsRepository), realEstatesRepo(realEstatesRepository)

{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 14);
    root->setSpacing(10);

    // top bar
    auto* top = new QHBoxLayout();
    refreshDataButton = new QPushButton("Оновити", this);
    top->addWidget(refreshDataButton);
    top->addStretch();
    root->addLayout(top);

    // table

    regionsTable = new QTableView(this);
    regionsTableModel = new RegionsTableModel(this);

    regionsTable->setModel(regionsTableModel);
    regionsTable->setItemDelegate(new PaddedItemDelegate(regionsTable));

    regionsTable->setAlternatingRowColors(true);
    regionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    regionsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    regionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    regionsTable->setSortingEnabled(true);
    regionsTable->setShowGrid(false);
    regionsTable->setWordWrap(false);
    regionsTable->setFocusPolicy(Qt::NoFocus);
    regionsTable->setStyleSheet("QTableView { border: none; background: #243238; color: #eaf6fb; }");

    regionsTable->horizontalHeader()->setStretchLastSection(true);
    regionsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    regionsTable->horizontalHeader()->setHighlightSections(false);
    regionsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    regionsTable->verticalHeader()->setVisible(false);
    regionsTable->verticalHeader()->setDefaultSectionSize(34);

    regionsTable->viewport()->setCursor(Qt::PointingHandCursor);

    root->addWidget(regionsTable, 1);

    connect(refreshDataButton, &QPushButton::clicked, this, &RegionsWidget::reload);

    reload();
}

void RegionsWidget::reload()
{
    try {
        QVector<Region> regions = regionsRepo.all();
        QVector<Settlement> settlements = settlementsRepo.all();
        QVector<RealEstate> realEstates = realEstatesRepo.all();
        regionsTableModel->setSettlements(std::move(settlements));
        regionsTableModel->setRealEstates(std::move(realEstates));

        regionsTableModel->setRegions(std::move(regions));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", QString("Помилка завантаження списку областей:\n%1").arg(e.what()));
    } catch (...) {
        QMessageBox::critical(this, "Error", "Помилка завантаження списку областей");
    }
}