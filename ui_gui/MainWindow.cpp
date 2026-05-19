#include "MainWindow.h"

#include <QListWidget>
#include <QStackedWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QApplication>
#include <QStyle>

#include "demands/DemandsWidget.h"
#include "districts/DistrictsWidget.h"
#include "offers/OffersWidget.h"
#include "regions/RegionsWidget.h"
#include "settlements/SettlementsWidget.h"
#include "territorialCommunities/TerritorialCommunitiesWidget.h"
#include "realEstates/RealEstatesWidget.h"
#include "matches/MatchesWidget.h"

MainWindow::MainWindow(
    const RegionsRepository& regionsRepo,
    const DistrictsRepository& districtsRepo,
    const TerritorialCommunitiesRepository& territorialCommunitiesRepo,
    const SettlementsRepository& settlementsRepo,
    const RealEstatesRepository& realEstatesRepo,
    const OffersRepository& offersRepo,
    const DemandsRepository& demandsRepo,
    QWidget* parent
) :
    QMainWindow(parent),
    m_regionsRepo(regionsRepo),
    m_districtsRepo(districtsRepo),
    m_territorialCommunitiesRepo(territorialCommunitiesRepo),
    m_settlementsRepo(settlementsRepo),
    m_realEstatesRepo(realEstatesRepo),
    m_offersRepo(offersRepo),
    m_demandsRepo(demandsRepo)
{
    setWindowTitle("RealtyAgency");
    setupUi();
}

QWidget* MainWindow::makePage(const QString& title, QWidget* parent)
{
    auto* page   = new QWidget(parent);
    auto* layout = new QVBoxLayout(page);
    auto* label  = new QLabel(title, page);

    QFont f = label->font();
    f.setPointSize(22);
    f.setBold(true);
    label->setFont(f);

    layout->setContentsMargins(24, 18, 24, 18);
    layout->addWidget(label);
    layout->addStretch();

    return page;
}

void MainWindow::setupUi()
{
    auto* central = new QWidget(this);
    auto* root    = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ===== Sidebar =====
    auto* sidebar = new QWidget(central);
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(260);

    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(14, 16, 14, 16);
    sidebarLayout->setSpacing(12);

    auto* header = new QLabel("RA  RealtyAgency", sidebar);
    header->setObjectName("SidebarHeader");
    sidebarLayout->addWidget(header);

    auto* line = new QFrame(sidebar);
    line->setFrameShape(QFrame::HLine);
    line->setObjectName("SidebarLine");
    sidebarLayout->addWidget(line);

    m_menu = new QListWidget(sidebar);
    m_menu->setObjectName("SidebarMenu");
    m_menu->setSelectionMode(QAbstractItemView::SingleSelection);
    m_menu->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_menu->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_menu->setFocusPolicy(Qt::NoFocus);
    m_menu->setSpacing(6);

    auto icon = [](QStyle::StandardPixmap sp) {
        return QApplication::style()->standardIcon(sp);
    };

    auto addItem = [&](const QIcon& ic, const QString& text) {
        auto* item = new QListWidgetItem(ic, text);
        item->setSizeHint(QSize(0, 44));
        m_menu->addItem(item);
    };

    addItem(icon(QStyle::SP_DirIcon),                  "Області");
    addItem(icon(QStyle::SP_DirIcon),                  "Райони");
    addItem(icon(QStyle::SP_DirIcon),                  "Територіальні громади");
    addItem(icon(QStyle::SP_DirIcon),               "Населені пункти");
    addItem(icon(QStyle::SP_DirIcon),               "Об'єкти нерухомості");
    addItem(icon(QStyle::SP_ArrowUp),                  "Пропозиції");
    addItem(icon(QStyle::SP_ArrowDown),        "Запити");
    addItem(icon(QStyle::SP_FileDialogContentsView),   "Підбір варіантів");

    sidebarLayout->addWidget(m_menu, 1);

    auto* footer = new QLabel("v0.1", sidebar);
    footer->setObjectName("SidebarFooter");
    sidebarLayout->addWidget(footer);

    // ===== Stack =====
    m_stack = new QStackedWidget(central);
    m_stack->setObjectName("Content");

    m_stack->addWidget(new RegionsWidget(m_regionsRepo, m_settlementsRepo, m_realEstatesRepo, m_stack));

    m_stack->addWidget(new DistrictsWidget(m_districtsRepo, m_regionsRepo, m_stack));
    m_stack->addWidget(new TerritorialCommunitiesWidget(m_territorialCommunitiesRepo, m_regionsRepo, m_districtsRepo, m_stack));
    m_stack->addWidget(new SettlementsWidget(m_settlementsRepo, m_regionsRepo, m_districtsRepo, m_territorialCommunitiesRepo, m_stack));
    m_stack->addWidget(new RealEstatesWidget(m_realEstatesRepo, m_settlementsRepo, m_regionsRepo, m_districtsRepo, m_territorialCommunitiesRepo, m_stack));
    m_stack->addWidget(new OffersWidget(m_offersRepo, m_realEstatesRepo, m_settlementsRepo, m_demandsRepo, m_stack));
    m_stack->addWidget(new DemandsWidget(m_demandsRepo, m_offersRepo, m_realEstatesRepo, m_settlementsRepo, m_stack));
    m_stack->addWidget(new MatchesWidget(m_offersRepo, m_demandsRepo, m_realEstatesRepo, m_settlementsRepo, m_stack));

    root->addWidget(sidebar);
    root->addWidget(m_stack);
    setCentralWidget(central);

    m_menu->setCurrentRow(0);
    m_stack->setCurrentIndex(0);

    connect(m_menu, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row >= 0 && row < m_stack->count())
            m_stack->setCurrentIndex(row);
    });

    // ===== Styles =====
    setStyleSheet(R"(
        QMainWindow { background: #1f2a30; }

        QWidget#Sidebar {
            background: #182126;
            border-right: 1px solid #10171b;
        }
        QLabel#SidebarHeader {
            color: #e7f0f4;
            font-size: 16px;
            font-weight: 700;
            padding: 8px 10px;
        }
        QFrame#SidebarLine {
            color: #0f1519;
            background: #0f1519;
            max-height: 1px;
        }
        QListWidget#SidebarMenu {
            background: transparent;
            border: none;
            outline: none;
            padding: 4px 2px;
            color: #cfe0e6;
            font-size: 14px;
        }
        QListWidget#SidebarMenu::item {
            padding: 10px 12px;
            margin: 0px 2px;
            border-radius: 10px;
        }
        QListWidget#SidebarMenu::item:hover {
            background: rgba(255, 255, 255, 0.06);
        }
        QListWidget#SidebarMenu::item:selected {
            background: rgba(0, 198, 255, 0.18);
            color: #eaf6fb;
        }
        QListWidget#SidebarMenu::item:selected:hover {
            background: rgba(0, 198, 255, 0.22);
        }
        QLabel#SidebarFooter {
            color: rgba(231, 240, 244, 0.55);
            padding: 6px 10px;
            font-size: 12px;
        }
        QWidget#Content { background: #243238; }

        QTableView {
            background: #243238;
            alternate-background-color: #2a3940;
            color: #eaf6fb;
            border: none;
            gridline-color: transparent;
            selection-background-color: rgba(0, 198, 255, 0.18);
            selection-color: #ffffff;
            outline: none;
        }
        QTableView::item {
            border: none;
            padding: 6px 10px;
        }
        QTableView::item:hover {
            background: rgba(255, 255, 255, 0.05);
        }
        QHeaderView::section {
            background: #1d2a30;
            color: #cfe0e6;
            border: none;
            border-bottom: 1px solid #10171b;
            padding: 8px 10px;
            font-weight: 600;
        }
        QTableCornerButton::section {
            background: #1d2a30;
            border: none;
        }

        QLineEdit, QComboBox, QDoubleSpinBox, QSpinBox {
            background: #1d2a30;
            color: #eaf6fb;
            border: 1px solid #2e3f47;
            border-radius: 6px;
            padding: 4px 8px;
            font-size: 13px;
        }
        QLineEdit:focus, QComboBox:focus, QDoubleSpinBox:focus, QSpinBox:focus {
            border: 1px solid #00c6ff;
        }
        QComboBox::drop-down { border: none; }
        QComboBox QAbstractItemView {
            background: #1d2a30;
            color: #eaf6fb;
            selection-background-color: rgba(0,198,255,0.18);
        }

        QPushButton {
            background: rgba(0, 198, 255, 0.15);
            color: #eaf6fb;
            border: 1px solid rgba(0, 198, 255, 0.3);
            border-radius: 7px;
            padding: 6px 18px;
            font-size: 13px;
        }
        QPushButton:hover {
            background: rgba(0, 198, 255, 0.25);
        }
        QPushButton:pressed {
            background: rgba(0, 198, 255, 0.35);
        }
    )");
}