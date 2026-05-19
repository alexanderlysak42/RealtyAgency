#include "MatchesWidget.h"

#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QGroupBox>

#include "core/models/Offer.h"
#include "core/models/Demand.h"
#include "core/models/RealEstate.h"
#include "core/models/Settlement.h"

#include "core/storage/OffersRepository.h"
#include "core/storage/DemandsRepository.h"
#include "core/storage/RealEstatesRepository.h"
#include "core/storage/SettlementsRepository.h"

#include "core/services/MatchingService.h"

#include "ui_gui/matches/MatchesTableModel.h"
#include "ui_gui/common/PaddedItemDelegate.h"

MatchesWidget::MatchesWidget(
    const OffersRepository&      offersRepo,
    const DemandsRepository&     demandsRepo,
    const RealEstatesRepository& realEstatesRepo,
    const SettlementsRepository& settlementsRepo,
    QWidget* parent
) : QWidget(parent),
    m_offersRepo(offersRepo),
    m_demandsRepo(demandsRepo),
    m_realEstatesRepo(realEstatesRepo),
    m_settlementsRepo(settlementsRepo)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(18, 14, 18, 14);
    root->setSpacing(10);

    // ── Панель фільтрів ──────────────────────────────────────────
    auto* filterBox = new QGroupBox("Пошук / Фільтр", this);
    filterBox->setStyleSheet(
        "QGroupBox { color: #7ec8e3; font-weight: 600; border: 1px solid #2e3f47;"
        "border-radius: 8px; margin-top: 6px; padding: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }"
        "QLabel { color: white; }"
    );

    auto* filterGrid = new QGridLayout(filterBox);
    filterGrid->setSpacing(8);

    // рядок 0: Тип | Адреса
    filterGrid->addWidget(new QLabel("Тип:", filterBox), 0, 0);
    m_typeFilter = new QComboBox(filterBox);
    m_typeFilter->addItem("Будь-який", -1);
    m_typeFilter->addItem("Квартира",  static_cast<int>(RealEstateType::Apartment));
    m_typeFilter->addItem("Будинок",   static_cast<int>(RealEstateType::House));
    m_typeFilter->addItem("Земля",     static_cast<int>(RealEstateType::Land));
    filterGrid->addWidget(m_typeFilter, 0, 1);

    filterGrid->addWidget(new QLabel("Адреса:", filterBox), 0, 2);
    m_addressFilter = new QLineEdit(filterBox);
    m_addressFilter->setPlaceholderText("частина адреси...");
    filterGrid->addWidget(m_addressFilter, 0, 3);

    // рядок 1: Макс.ціна | Кімнат від | Кімнат до
    filterGrid->addWidget(new QLabel("Макс. ціна:", filterBox), 1, 0);
    m_maxPriceFilter = new QDoubleSpinBox(filterBox);
    m_maxPriceFilter->setRange(0, 99'999'999);
    m_maxPriceFilter->setSingleStep(1000);
    m_maxPriceFilter->setSpecialValueText("Будь-яка");  // 0 = не обмежено
    m_maxPriceFilter->setSuffix(" грн");
    filterGrid->addWidget(m_maxPriceFilter, 1, 1);

    filterGrid->addWidget(new QLabel("Кімнат від:", filterBox), 1, 2);
    m_minRoomsFilter = new QSpinBox(filterBox);
    m_minRoomsFilter->setRange(0, 20);
    m_minRoomsFilter->setSpecialValueText("Будь-яка");
    filterGrid->addWidget(m_minRoomsFilter, 1, 3);

    filterGrid->addWidget(new QLabel("до:", filterBox), 1, 4);
    m_maxRoomsFilter = new QSpinBox(filterBox);
    m_maxRoomsFilter->setRange(0, 20);
    m_maxRoomsFilter->setSpecialValueText("Будь-яка");
    filterGrid->addWidget(m_maxRoomsFilter, 1, 5);

    // рядок 2: кнопки
    m_searchBtn = new QPushButton("Знайти", filterBox);
    m_resetBtn  = new QPushButton("Скинути", filterBox);
    auto* btnRow = new QHBoxLayout();
    btnRow->addWidget(m_searchBtn);
    btnRow->addWidget(m_resetBtn);
    btnRow->addStretch();
    filterGrid->addLayout(btnRow, 2, 0, 1, 6);

    root->addWidget(filterBox);

    // ── Top bar ──────────────────────────────────────────────────
    auto* top = new QHBoxLayout();
    m_refreshBtn = new QPushButton("Refresh", this);
    m_countLabel = new QLabel("Знайдено: 0 пар", this);
    m_countLabel->setStyleSheet("color: #7ec8e3; font-size: 13px;");
    top->addWidget(m_refreshBtn);
    top->addStretch();
    top->addWidget(m_countLabel);
    root->addLayout(top);

    // ── Таблиця ──────────────────────────────────────────────────
    m_table = new QTableView(this);
    m_model = new MatchesTableModel(this);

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

    // ── Сигнали ──────────────────────────────────────────────────
    connect(m_refreshBtn, &QPushButton::clicked, this, &MatchesWidget::reload);
    connect(m_searchBtn,  &QPushButton::clicked, this, &MatchesWidget::applyFilter);
    connect(m_resetBtn,   &QPushButton::clicked, this, &MatchesWidget::resetFilter);

    // Enter в полі адреси → пошук
    connect(m_addressFilter, &QLineEdit::returnPressed, this, &MatchesWidget::applyFilter);

    reload();
}

// ── приватні методи ───────────────────────────────────────────────────────────

bool MatchesWidget::passesFilter(const MatchResult& r) const
{
    const RealEstate& re = r.realEstate;

    // Тип
    const int typeVal = m_typeFilter->currentData().toInt();
    if (typeVal != -1 && static_cast<int>(re.type) != typeVal)
        return false;

    // Макс. ціна
    const double maxPrice = m_maxPriceFilter->value();
    if (maxPrice > 0.0 && r.offer.price > maxPrice)
        return false;

    // Кімнати (тільки не для землі)
    if (re.type != RealEstateType::Land) {
        const int minR = m_minRoomsFilter->value();
        const int maxR = m_maxRoomsFilter->value();
        if (minR > 0 && re.rooms < minR) return false;
        if (maxR > 0 && re.rooms > maxR) return false;
    }

    // Адреса (часткове співпадіння, без урахування регістру)
    const QString addrFilter = m_addressFilter->text().trimmed();
    if (!addrFilter.isEmpty() &&
        !re.address.contains(addrFilter, Qt::CaseInsensitive))
        return false;

    return true;
}

// ── слоти ─────────────────────────────────────────────────────────────────────

void MatchesWidget::reload()
{
    try {
        QString err;

        const QVector<Offer>      offers      = m_offersRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<Demand>     demands     = m_demandsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<RealEstate> realEstates = m_realEstatesRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        const QVector<Settlement> settlements = m_settlementsRepo.all(&err);
        if (!err.isEmpty()) { QMessageBox::critical(this, "Error", err); return; }

        QHash<QString, QString> settlementNames;
        for (const Settlement& s : settlements)
            settlementNames.insert(s.code, s.name);

        m_allMatches = MatchingService::findAllMatches(offers, demands, realEstates);

        m_model->setSettlementNamesByCode(settlementNames);

        applyFilter();  // одразу фільтруємо після завантаження

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", QString("Помилка:\n%1").arg(e.what()));
    } catch (...) {
        QMessageBox::critical(this, "Error", "Невідома помилка");
    }
}

void MatchesWidget::applyFilter()
{
    QVector<MatchResult> filtered;
    filtered.reserve(m_allMatches.size());

    for (const MatchResult& r : m_allMatches) {
        if (passesFilter(r))
            filtered.append(r);
    }

    m_model->setMatches(filtered);
    m_countLabel->setText(QString("Знайдено: %1 пар").arg(filtered.size()));
    m_table->sortByColumn(0, Qt::AscendingOrder);
}

void MatchesWidget::resetFilter()
{
    m_typeFilter->setCurrentIndex(0);
    m_maxPriceFilter->setValue(0);
    m_minRoomsFilter->setValue(0);
    m_maxRoomsFilter->setValue(0);
    m_addressFilter->clear();
    applyFilter();
}

