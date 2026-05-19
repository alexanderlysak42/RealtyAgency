#include "CreateRealEstateDialog.h"

#include <QComboBox>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QLabel>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QPushButton>

CreateRealEstateDialog::CreateRealEstateDialog(
    const QVector<Region>&               regions,
    const QVector<District>&             districts,
    const QVector<TerritorialCommunity>& communities,
    const QVector<Settlement>&           settlements,
    QWidget* parent
) : QDialog(parent),
    m_regions(regions),
    m_districts(districts),
    m_communities(communities),
    m_settlements(settlements)
{
    setWindowTitle("Додати нерухомість");
    setMinimumWidth(460);

    auto* root = new QVBoxLayout(this);
    root->setSpacing(12);

    auto* form = new QFormLayout();
    form->setSpacing(8);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // ── Каскадне розташування ─────────────────────────────────────

    m_regionCombo = new QComboBox(this);
    m_regionCombo->addItem("— Оберіть область —", "");
    for (const Region& r : regions)
        m_regionCombo->addItem(r.name, r.code);
    form->addRow("Область:", m_regionCombo);

    m_districtCombo = new QComboBox(this);
    m_districtCombo->addItem("— спочатку область —", "");
    m_districtCombo->setEnabled(false);
    form->addRow("Район:", m_districtCombo);

    m_communityCombo = new QComboBox(this);
    m_communityCombo->addItem("— спочатку район —", "");
    m_communityCombo->setEnabled(false);
    form->addRow("Громада:", m_communityCombo);

    m_settlementCombo = new QComboBox(this);
    m_settlementCombo->addItem("— спочатку громаду —", "");
    m_settlementCombo->setEnabled(false);
    form->addRow("Населений пункт:", m_settlementCombo);

    // ── Розділювач ────────────────────────────────────────────────
    auto* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("color: #2e3f47;");

    // ── Характеристики об'єкту ────────────────────────────────────

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItem("Квартира", static_cast<int>(RealEstateType::Apartment));
    m_typeCombo->addItem("Будинок",  static_cast<int>(RealEstateType::House));
    m_typeCombo->addItem("Земля",    static_cast<int>(RealEstateType::Land));
    form->addRow("Тип:", m_typeCombo);

    m_addressEdit = new QLineEdit(this);
    m_addressEdit->setPlaceholderText("вул. Шевченка, 12");
    form->addRow("Адреса:", m_addressEdit);

    m_roomsLabel = new QLabel("Кімнат:");
    m_roomsSpin  = new QSpinBox(this);
    m_roomsSpin->setRange(1, 20);
    m_roomsSpin->setValue(1);
    form->addRow(m_roomsLabel, m_roomsSpin);

    m_areaLabel = new QLabel("Площа (м²):");
    m_areaSpin  = new QDoubleSpinBox(this);
    m_areaSpin->setRange(1.0, 9999.0);
    m_areaSpin->setDecimals(1);
    m_areaSpin->setValue(40.0);
    form->addRow(m_areaLabel, m_areaSpin);

    m_landAreaLabel = new QLabel("Площа землі (га):");
    m_landAreaSpin  = new QDoubleSpinBox(this);
    m_landAreaSpin->setRange(0.01, 9999.0);
    m_landAreaSpin->setDecimals(2);
    m_landAreaSpin->setValue(0.10);
    m_landAreaSpin->setVisible(false);
    m_landAreaLabel->setVisible(false);
    form->addRow(m_landAreaLabel, m_landAreaSpin);

    m_descEdit = new QTextEdit(this);
    m_descEdit->setFixedHeight(70);
    m_descEdit->setPlaceholderText("Додаткова інформація...");
    form->addRow("Опис:", m_descEdit);

    root->addLayout(form);
    root->addWidget(line);

    auto* btns = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btns->button(QDialogButtonBox::Ok)->setText("Зберегти");
    btns->button(QDialogButtonBox::Cancel)->setText("Скасувати");
    root->addWidget(btns);

    // ── Сигнали ───────────────────────────────────────────────────
    connect(m_regionCombo,    &QComboBox::currentIndexChanged, this, &CreateRealEstateDialog::onRegionChanged);
    connect(m_districtCombo,  &QComboBox::currentIndexChanged, this, &CreateRealEstateDialog::onDistrictChanged);
    connect(m_communityCombo, &QComboBox::currentIndexChanged, this, &CreateRealEstateDialog::onCommunityChanged);
    connect(m_typeCombo,      &QComboBox::currentIndexChanged, this, &CreateRealEstateDialog::onTypeChanged);
    connect(btns, &QDialogButtonBox::accepted, this, &CreateRealEstateDialog::onAccept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

RealEstate CreateRealEstateDialog::result() const { return m_result; }

// ── каскадне заповнення ───────────────────────────────────────────────────────

void CreateRealEstateDialog::populateDistricts(const QString& regionCode)
{
    m_districtCombo->blockSignals(true);
    m_districtCombo->clear();
    m_districtCombo->addItem("— Оберіть район —", "");

    for (const District& d : m_districts) {
        if (d.regionCode == regionCode)
            m_districtCombo->addItem(d.name, d.code);
    }

    m_districtCombo->setEnabled(m_districtCombo->count() > 1);
    m_districtCombo->blockSignals(false);

    // скинути нижні рівні
    populateCommunities("");
}

void CreateRealEstateDialog::populateCommunities(const QString& districtCode)
{
    m_communityCombo->blockSignals(true);
    m_communityCombo->clear();
    m_communityCombo->addItem("— Оберіть громаду —", "");

    if (!districtCode.isEmpty()) {
        for (const TerritorialCommunity& c : m_communities) {
            if (c.districtCode == districtCode)
                m_communityCombo->addItem(c.name, c.code);
        }
    }

    m_communityCombo->setEnabled(m_communityCombo->count() > 1);
    m_communityCombo->blockSignals(false);

    populateSettlements("");
}

void CreateRealEstateDialog::populateSettlements(const QString& communityCode)
{
    m_settlementCombo->blockSignals(true);
    m_settlementCombo->clear();
    m_settlementCombo->addItem("— Оберіть населений пункт —", "");

    if (!communityCode.isEmpty()) {
        for (const Settlement& s : m_settlements) {
            if (s.territorialCommunityCode == communityCode)
                m_settlementCombo->addItem(s.name, s.code);
        }
    }

    m_settlementCombo->setEnabled(m_settlementCombo->count() > 1);
    m_settlementCombo->blockSignals(false);
}

// ── слоти ─────────────────────────────────────────────────────────────────────

void CreateRealEstateDialog::onRegionChanged()
{
    const QString code = m_regionCombo->currentData().toString();
    populateDistricts(code);
}

void CreateRealEstateDialog::onDistrictChanged()
{
    const QString code = m_districtCombo->currentData().toString();
    populateCommunities(code);
}

void CreateRealEstateDialog::onCommunityChanged()
{
    const QString code = m_communityCombo->currentData().toString();
    populateSettlements(code);
}

void CreateRealEstateDialog::onTypeChanged()
{
    const bool isLand = (m_typeCombo->currentData().toInt()
                         == static_cast<int>(RealEstateType::Land));
    m_roomsLabel->setVisible(!isLand);
    m_roomsSpin->setVisible(!isLand);
    m_areaLabel->setVisible(!isLand);
    m_areaSpin->setVisible(!isLand);
    m_landAreaLabel->setVisible(isLand);
    m_landAreaSpin->setVisible(isLand);
}

void CreateRealEstateDialog::onAccept()
{
    if (m_settlementCombo->currentData().toString().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Оберіть населений пункт.");
        return;
    }
    if (m_addressEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть адресу.");
        return;
    }

    const RealEstateType type = static_cast<RealEstateType>(
        m_typeCombo->currentData().toInt());

    m_result.type         = type;
    m_result.settlementCode = m_settlementCombo->currentData().toString();
    m_result.address      = m_addressEdit->text().trimmed();
    m_result.description  = m_descEdit->toPlainText().trimmed();

    if (type == RealEstateType::Land) {
        m_result.landArea = m_landAreaSpin->value();
        m_result.rooms    = 0;
        m_result.area     = 0.0;
    } else {
        m_result.rooms    = m_roomsSpin->value();
        m_result.area     = m_areaSpin->value();
        m_result.landArea = 0.0;
    }

    accept();
}