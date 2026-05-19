#include "RealEstatesWidget.h"

#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>

#include "core/models/RealEstate.h"
#include "core/models/Settlement.h"
#include "core/models/Region.h"
#include "core/models/District.h"
#include "core/models/TerritorialCommunity.h"

#include "core/storage/RealEstatesRepository.h"
#include "core/storage/SettlementsRepository.h"
#include "core/storage/RegionsRepository.h"
#include "core/storage/DistrictsRepository.h"
#include "core/storage/TerritorialCommunitiesRepository.h"

#include "ui_gui/realEstates/RealEstatesTableModel.h"
#include "ui_gui/realEstates/CreateRealEstateDialog.h"
#include "ui_gui/common/PaddedItemDelegate.h"

RealEstatesWidget::RealEstatesWidget(
    const RealEstatesRepository&          realEstatesRepo,
    const SettlementsRepository&          settlementsRepo,
    const RegionsRepository&              regionsRepo,
    const DistrictsRepository&            districtsRepo,
    const TerritorialCommunitiesRepository& communitiesRepo,
    QWidget* parent
) : QWidget(parent),
    m_realEstatesRepo(realEstatesRepo),
    m_settlementsRepo(settlementsRepo),
    m_regionsRepo(regionsRepo),
    m_districtsRepo(districtsRepo),
    m_communitiesRepo(communitiesRepo)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 14);
    root->setSpacing(10);

    auto* top = new QHBoxLayout();
    m_refreshBtn = new QPushButton("Refresh", this);
    m_createBtn  = new QPushButton("+ Додати", this);
    m_deleteBtn  = new QPushButton("Видалити", this);
    m_deleteBtn->setEnabled(false);
    top->addWidget(m_refreshBtn);
    top->addWidget(m_createBtn);
    top->addWidget(m_deleteBtn);
    top->addStretch();
    root->addLayout(top);

    m_table = new QTableView(this);
    m_model = new RealEstatesTableModel(this);

    m_table->setModel(m_model);
    m_table->setItemDelegate(new PaddedItemDelegate(m_table));
    m_table->setAlternatingRowColors(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSortingEnabled(true);
    m_table->setShowGrid(false);
    m_table->setWordWrap(false);
    m_table->setFocusPolicy(Qt::NoFocus);
    m_table->setStyleSheet("QTableView { border: none; background: #243238; color: #eaf6fb; }");

    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setHighlightSections(false);
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(34);

    root->addWidget(m_table, 1);

    connect(m_refreshBtn, &QPushButton::clicked, this, &RealEstatesWidget::reload);
    connect(m_createBtn,  &QPushButton::clicked, this, &RealEstatesWidget::onCreate);
    connect(m_deleteBtn,  &QPushButton::clicked, this, &RealEstatesWidget::onDelete);

    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, [this](const QItemSelection& selected) {
                m_deleteBtn->setEnabled(!selected.isEmpty());
            });

    reload();
}

void RealEstatesWidget::reload()
{
    try {
        QString err;

        const QVector<RealEstate> realEstates = m_realEstatesRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<Settlement> settlements = m_settlementsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        QHash<QString, QString> settlementNames;
        for (const Settlement& s : settlements)
            settlementNames.insert(s.code, s.name);

        m_model->setSettlementNamesByCode(settlementNames);
        m_model->setRealEstates(realEstates);
        m_table->sortByColumn(0, Qt::AscendingOrder);

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (...) {
        QMessageBox::critical(this, "Error", "Невідома помилка");
    }
}

void RealEstatesWidget::onDelete()
{
    const int row = m_table->currentIndex().row();
    if (row < 0) return;

    const RealEstate& re = m_model->realEstateAt(row);

    const auto answer = QMessageBox::question(
        this, "Видалення",
        QString("Видалити об'єкт нерухомості #%1 (%2)?").arg(re.id).arg(re.address),
        QMessageBox::Yes | QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    QString err;
    if (!m_realEstatesRepo.removeById(re.id, &err)) {
        QMessageBox::critical(this, "Помилка видалення", err);
        return;
    }

    reload();
}

void RealEstatesWidget::onCreate()
{
    try {
        QString err;

        const QVector<Region>               regions     = m_regionsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<District>             districts   = m_districtsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<TerritorialCommunity> communities = m_communitiesRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<Settlement>           settlements = m_settlementsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        CreateRealEstateDialog dlg(regions, districts, communities, settlements, this);
        if (dlg.exec() != QDialog::Accepted) return;

        RealEstate re = dlg.result();

        if (!m_realEstatesRepo.add(re, &err)) {
            QMessageBox::critical(this, "Помилка збереження", err);
            return;
        }

        reload();

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}