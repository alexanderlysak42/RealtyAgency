#include "DistrictsWidget.h"

#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>

#include "core/models/Region.h"
#include "core/storage/DistrictsRepository.h"
#include "core/storage/RegionsRepository.h"
#include "ui_gui/districts/DistrictsTableModel.h"
#include "ui_gui/common/PaddedItemDelegate.h"
#include "ui_gui/common/DistrictRealEstatesLinkDelegate.h"

DistrictsWidget::DistrictsWidget(
    const DistrictsRepository& districtsRepo,
    const RegionsRepository& regionsRepo,
    QWidget* parent
) : QWidget(parent), m_districtsRepo(districtsRepo), m_regionsRepo(regionsRepo)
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

    auto* districtRealEstatesLinkDelegate = new DistrictRealEstatesLinkDelegate(this);

    // table
    m_table = new QTableView(this);
    m_model = new DistrictsTableModel(this);

    m_table->setModel(m_model);
    m_table->setItemDelegate(new PaddedItemDelegate(m_table));

    m_table->setItemDelegateForColumn(4, districtRealEstatesLinkDelegate);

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

    connect(m_refreshBtn, &QPushButton::clicked, this, &DistrictsWidget::reload);

    connect(districtRealEstatesLinkDelegate, &DistrictRealEstatesLinkDelegate::linkClicked,
        this, [](const QString& code) {
            qDebug() << "Открыть RealEstates для района:" << code;
            // Здесь открывайте нужный виджет/диалог
        });

    reload();
}

void DistrictsWidget::reload()
{
    try {
        QString districtsError;
        const QVector<District> districts = m_districtsRepo.all(&districtsError);

        if (!districtsError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load districts:\n%1").arg(districtsError));
            return;
        }

        QString regionsError;
        const QVector<Region> regions = m_regionsRepo.all(&regionsError);

        if (!regionsError.isEmpty()) {
            QMessageBox::critical(this, "Error",
                                  QString("Failed to load regions:\n%1").arg(regionsError));
            return;
        }

        QHash<QString, QString> regionNamesByCode;
        for (const Region& region : regions) {
            regionNamesByCode.insert(region.code, region.name);
        }

        m_model->setRegionNamesByCode(regionNamesByCode);
        m_model->setDistricts(districts);

        m_table->sortByColumn(0, Qt::AscendingOrder);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", QString("Failed to load districts:\n%1").arg(e.what()));
    } catch (...) {
        QMessageBox::critical(this, "Error", "Failed to load districts (unknown error)");
    }
}