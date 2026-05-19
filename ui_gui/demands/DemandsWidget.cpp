#include "DemandsWidget.h"

#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>

#include "core/models/Demand.h"
#include "core/models/Offer.h"
#include "core/models/RealEstate.h"
#include "core/models/Settlement.h"

#include "core/storage/DemandsRepository.h"
#include "core/storage/OffersRepository.h"
#include "core/storage/RealEstatesRepository.h"
#include "core/storage/SettlementsRepository.h"

#include "core/services/MatchingService.h"

#include "ui_gui/demands/DemandsTableModel.h"
#include "ui_gui/demands/CreateDemandDialog.h"
#include "ui_gui/matches/MatchesTableModel.h"
#include "ui_gui/common/PaddedItemDelegate.h"

DemandsWidget::DemandsWidget(
    const DemandsRepository&     demandsRepo,
    const OffersRepository&      offersRepo,
    const RealEstatesRepository& realEstatesRepo,
    const SettlementsRepository& settlementsRepo,
    QWidget* parent
) : QWidget(parent),
    m_demandsRepo(demandsRepo),
    m_offersRepo(offersRepo),
    m_realEstatesRepo(realEstatesRepo),
    m_settlementsRepo(settlementsRepo)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 14);
    root->setSpacing(10);

    auto* top = new QHBoxLayout();
    m_refreshBtn    = new QPushButton("Refresh", this);
    m_createBtn     = new QPushButton("+ Додати", this);
    m_deleteBtn     = new QPushButton("Видалити", this);
    m_findOffersBtn = new QPushButton("Підібрати пропозиції", this);
    m_deleteBtn->setEnabled(false);
    m_findOffersBtn->setEnabled(false);
    top->addWidget(m_refreshBtn);
    top->addWidget(m_createBtn);
    top->addWidget(m_deleteBtn);
    top->addWidget(m_findOffersBtn);
    top->addStretch();
    root->addLayout(top);

    m_table = new QTableView(this);
    m_model = new DemandsTableModel(this);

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

    connect(m_refreshBtn,    &QPushButton::clicked, this, &DemandsWidget::reload);
    connect(m_createBtn,     &QPushButton::clicked, this, &DemandsWidget::onCreate);
    connect(m_deleteBtn,     &QPushButton::clicked, this, &DemandsWidget::onDelete);
    connect(m_findOffersBtn, &QPushButton::clicked, this, &DemandsWidget::onFindOffers);

    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, [this](const QItemSelection& selected) {
                const bool has = !selected.isEmpty();
                m_deleteBtn->setEnabled(has);
                m_findOffersBtn->setEnabled(has);
            });

    reload();
}

void DemandsWidget::reload()
{
    try {
        QString err;
        const QVector<Demand> demands = m_demandsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        m_model->setDemands(demands);
        m_table->sortByColumn(0, Qt::AscendingOrder);
        m_findOffersBtn->setEnabled(false);

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (...) {
        QMessageBox::critical(this, "Error", "Невідома помилка");
    }
}

void DemandsWidget::onDelete()
{
    const int row = m_table->currentIndex().row();
    if (row < 0) return;

    const Demand& demand = m_model->demandAt(row);

    const auto answer = QMessageBox::question(
        this, "Видалення",
        QString("Видалити заявку #%1 (%2)?").arg(demand.id).arg(demand.contactName),
        QMessageBox::Yes | QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    QString err;
    if (!m_demandsRepo.removeById(demand.id, &err)) {
        QMessageBox::critical(this, "Помилка видалення", err);
        return;
    }

    reload();
}

void DemandsWidget::onCreate()
{
    CreateDemandDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    Demand demand = dlg.result();

    QString err;
    demand.id = m_demandsRepo.nextId(&err);
    if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

    if (!m_demandsRepo.add(demand, &err)) {
        QMessageBox::critical(this, "Помилка збереження", err);
        return;
    }

    reload();
}

void DemandsWidget::onFindOffers()
{
    const int row = m_table->currentIndex().row();
    if (row < 0) return;

    try {
        QString err;

        const Demand& demand = m_model->demandAt(row);

        const QVector<Offer>      offers      = m_offersRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<RealEstate> realEstates = m_realEstatesRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<Settlement> settlements = m_settlementsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<MatchResult> matches =
            MatchingService::findOffersForDemand(demand, offers, realEstates);

        // ── Діалог з результатами ─────────────────────────────────
        auto* dlg = new QDialog(this);
        dlg->setWindowTitle(QString("Пропозиції для запиту #%1 (%2)")
                                .arg(demand.id)
                                .arg(demand.contactName));
        dlg->resize(900, 400);

        auto* layout = new QVBoxLayout(dlg);
        layout->setContentsMargins(14, 14, 14, 14);
        layout->setSpacing(8);

        auto* infoLabel = new QLabel(
            QString("Знайдено пропозицій: <b>%1</b>").arg(matches.size()), dlg);
        infoLabel->setStyleSheet("color: #7ec8e3; font-size: 13px;");
        layout->addWidget(infoLabel);

        auto* table = new QTableView(dlg);
        auto* model = new MatchesTableModel(dlg);

        QHash<QString, QString> settlementNames;
        for (const Settlement& s : settlements)
            settlementNames.insert(s.code, s.name);

        model->setSettlementNamesByCode(settlementNames);
        model->setMatches(matches);

        table->setModel(model);
        table->setItemDelegate(new PaddedItemDelegate(table));
        table->setAlternatingRowColors(true);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setSortingEnabled(true);
        table->setShowGrid(false);
        table->setWordWrap(false);
        table->setFocusPolicy(Qt::NoFocus);
        table->horizontalHeader()->setStretchLastSection(true);
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        table->verticalHeader()->setVisible(false);
        table->verticalHeader()->setDefaultSectionSize(34);

        layout->addWidget(table, 1);

        auto* closeBtn = new QPushButton("Закрити", dlg);
        connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
        auto* btnRow = new QHBoxLayout();
        btnRow->addStretch();
        btnRow->addWidget(closeBtn);
        layout->addLayout(btnRow);

        dlg->exec();

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    } catch (...) {
        QMessageBox::critical(this, "Error", "Невідома помилка");
    }
}
