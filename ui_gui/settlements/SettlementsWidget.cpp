#include "SettlementsWidget.h"

#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>

#include "core/models/Settlement.h"
#include "core/models/Region.h"
#include "core/models/District.h"
#include "core/models/TerritorialCommunity.h"

#include "core/storage/SettlementsRepository.h"
#include "core/storage/RegionsRepository.h"
#include "core/storage/DistrictsRepository.h"
#include "core/storage/TerritorialCommunitiesRepository.h"

#include "ui_gui/settlements/SettlementsTableModel.h"
#include "ui_gui/common/PaddedItemDelegate.h"
#include "ui_gui/common/SettlementRealEstatesLinkDelegate.h"

SettlementsWidget::SettlementsWidget(

    const SettlementsRepository& settlementsRepo,
    const RegionsRepository& regionsRepo,
    const DistrictsRepository& districtsRepo,
    const TerritorialCommunitiesRepository& territorialCommunitiesRepo,
    QWidget* parent

) : QWidget(parent),
    m_settlementsRepo(settlementsRepo),
    m_regionsRepo(regionsRepo),
    m_districtsRepo(districtsRepo),
    m_territorialCommunitiesRepo(territorialCommunitiesRepo)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 14);
    root->setSpacing(10);

    // top bar
    auto* top = new QHBoxLayout();
    m_refreshBtn = new QPushButton("Refresh", this);
    top->addWidget(m_refreshBtn);
    top->addStretch();
    root->addLayout(top);

    auto* settlementRealEstatesLinkDelegate = new SettlementRealEstatesLinkDelegate(this);

    // table
    m_table = new QTableView(this);
    m_model = new SettlementsTableModel(this);

    m_table->setModel(m_model);
    m_table->setItemDelegate(new PaddedItemDelegate(m_table));

    m_table->setItemDelegateForColumn(6, settlementRealEstatesLinkDelegate);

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

    m_table->viewport()->setCursor(Qt::PointingHandCursor);

    root->addWidget(m_table, 1);

    connect(m_refreshBtn, &QPushButton::clicked, this, &SettlementsWidget::reload);

    connect(settlementRealEstatesLinkDelegate, &SettlementRealEstatesLinkDelegate::linkClicked,
        this, [](const QString& code) {
            qDebug() << "Открыть RealEstates для населеного пункту:" << code;
            // Здесь открывайте нужный виджет/диалог
        });

    reload();
}

void SettlementsWidget::reload()
{
    try {

        QString settlementsError;
        const QVector<Settlement> settlements = m_settlementsRepo.all(&settlementsError);

        if (!settlementsError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load settlements:\n%1").arg(settlementsError));
            return;
        }

        QString regionsError;
        const QVector<Region> regions = m_regionsRepo.all(&regionsError);

        if (!regionsError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load regions:\n%1").arg(regionsError));
            return;
        }

        QString districtsError;
        const QVector<District> districts = m_districtsRepo.all(&districtsError);

        if (!districtsError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load districts:\n%1").arg(districtsError));
            return;
        }

        QString territorialCommunitiesError;
        const QVector<TerritorialCommunity> territorialCommunities = m_territorialCommunitiesRepo.all(&territorialCommunitiesError);

        if (!territorialCommunitiesError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load territorial communities:\n%1").arg(territorialCommunitiesError));
            return;
        }

        QHash<QString, QString> regionNamesByCode;
        for (const Region& region : regions) {
            regionNamesByCode.insert(region.code, region.name);
        }

        QHash<QString, QString> districtNamesByCode;
        for (const District& district : districts) {
            districtNamesByCode.insert(district.code, district.name);
        }

        QHash<QString, QString> territorialCommunityNamesByCode;
        for (const TerritorialCommunity& territorialCommunity : territorialCommunities) {
            territorialCommunityNamesByCode.insert(territorialCommunity.code, territorialCommunity.name);
        }

        m_model->setRegionNamesByCode(regionNamesByCode);
        m_model->setDistrictNamesByCode(districtNamesByCode);
        m_model->setTerritorialCommunityNamesByCode(territorialCommunityNamesByCode);

        m_model->setSettlements(settlements);

        m_table->sortByColumn(0, Qt::AscendingOrder);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", QString("Failed to load settlements:\n%1").arg(e.what()));
    } catch (...) {
        QMessageBox::critical(this, "Error", "Failed to load settlements (unknown error)");
    }
}