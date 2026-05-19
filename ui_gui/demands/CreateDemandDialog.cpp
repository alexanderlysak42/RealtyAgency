#include "CreateDemandDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include "core/models/enums/RealEstateType.h"

CreateDemandDialog::CreateDemandDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Додати запит покупця");
    setMinimumWidth(440);

    auto* root = new QVBoxLayout(this);
    auto* form = new QFormLayout();
    form->setSpacing(10);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // Тип нерухомості
    m_anyType = new QCheckBox("Будь-який тип", this);
    m_anyType->setChecked(true);
    form->addRow("Тип:", m_anyType);

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItem("Квартира", static_cast<int>(RealEstateType::Apartment));
    m_typeCombo->addItem("Будинок",  static_cast<int>(RealEstateType::House));
    m_typeCombo->addItem("Земля",    static_cast<int>(RealEstateType::Land));
    m_typeCombo->setEnabled(false);
    form->addRow("", m_typeCombo);

    // Кімнати
    auto* roomsRow = new QHBoxLayout();
    m_minRooms = new QSpinBox(this);
    m_minRooms->setRange(0, 20);
    m_minRooms->setSpecialValueText("Будь-яка");
    m_maxRooms = new QSpinBox(this);
    m_maxRooms->setRange(0, 20);
    m_maxRooms->setSpecialValueText("Будь-яка");
    roomsRow->addWidget(new QLabel("від", this));
    roomsRow->addWidget(m_minRooms);
    roomsRow->addWidget(new QLabel("до", this));
    roomsRow->addWidget(m_maxRooms);
    roomsRow->addStretch();
    form->addRow("Кімнат:", roomsRow);

    // Площа
    auto* areaRow = new QHBoxLayout();
    m_minArea = new QDoubleSpinBox(this);
    m_minArea->setRange(0, 9999);
    m_minArea->setDecimals(0);
    m_minArea->setSuffix(" м²");
    m_minArea->setSpecialValueText("Будь-яка");
    m_maxArea = new QDoubleSpinBox(this);
    m_maxArea->setRange(0, 9999);
    m_maxArea->setDecimals(0);
    m_maxArea->setSuffix(" м²");
    m_maxArea->setSpecialValueText("Будь-яка");
    areaRow->addWidget(new QLabel("від", this));
    areaRow->addWidget(m_minArea);
    areaRow->addWidget(new QLabel("до", this));
    areaRow->addWidget(m_maxArea);
    areaRow->addStretch();
    form->addRow("Площа:", areaRow);

    // Макс. ціна
    m_maxPrice = new QDoubleSpinBox(this);
    m_maxPrice->setRange(0, 99'999'999);
    m_maxPrice->setDecimals(0);
    m_maxPrice->setSingleStep(5000);
    m_maxPrice->setSuffix(" грн");
    m_maxPrice->setSpecialValueText("Не обмежено");
    form->addRow("Макс. ціна:", m_maxPrice);

    // Контакти
    m_contactName = new QLineEdit(this);
    m_contactName->setPlaceholderText("Іваненко Іван Іванович");
    form->addRow("ПІБ покупця:", m_contactName);

    m_contactPhone = new QLineEdit(this);
    m_contactPhone->setPlaceholderText("+380 XX XXX XX XX");
    form->addRow("Телефон:", m_contactPhone);

    m_notes = new QLineEdit(this);
    m_notes->setPlaceholderText("Додаткові умови...");
    form->addRow("Примітки:", m_notes);

    root->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btns->button(QDialogButtonBox::Ok)->setText("Зберегти");
    btns->button(QDialogButtonBox::Cancel)->setText("Скасувати");
    root->addWidget(btns);

    connect(m_anyType, &QCheckBox::toggled, this, &CreateDemandDialog::onTypeToggled);
    connect(btns, &QDialogButtonBox::accepted, this, &CreateDemandDialog::onAccept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

Demand CreateDemandDialog::result() const { return m_result; }

void CreateDemandDialog::onTypeToggled(const bool anyType) const {
    m_typeCombo->setEnabled(!anyType);
}

void CreateDemandDialog::onAccept()
{
    if (m_contactName->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть ПІБ покупця.");
        return;
    }
    if (m_contactPhone->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть телефон покупця.");
        return;
    }

    const bool anyType = m_anyType->isChecked();
    const bool hasCriteria = !anyType
        || m_maxPrice->value() > 0.0
        || m_minRooms->value() > 0
        || m_maxRooms->value() > 0
        || m_minArea->value() > 0.0
        || m_maxArea->value() > 0.0;

    if (!hasCriteria) {
        QMessageBox::warning(this, "Помилка", "Задайте хоча б один критерій пошуку (тип, ціна, кімнати або площа).");
        return;
    }

    m_result.anyType = anyType;
    m_result.type = static_cast<RealEstateType>(m_typeCombo->currentData().toInt());
    m_result.minRooms = m_minRooms->value();
    m_result.maxRooms = m_maxRooms->value();
    m_result.minArea = m_minArea->value();
    m_result.maxArea = m_maxArea->value();
    m_result.maxPrice = m_maxPrice->value();
    m_result.contactName = m_contactName->text().trimmed();
    m_result.contactPhone = m_contactPhone->text().trimmed();
    m_result.notes = m_notes->text().trimmed();

    accept();
}