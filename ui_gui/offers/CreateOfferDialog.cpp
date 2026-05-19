#include "CreateOfferDialog.h"

#include <QComboBox>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>

CreateOfferDialog::CreateOfferDialog(
    const QVector<RealEstate>& realEstates,
    const QHash<QString, QString>& settlementNames,
    QWidget* parent
) : QDialog(parent)
{
    setWindowTitle("Додати пропозицію");
    setMinimumWidth(420);

    auto* root = new QVBoxLayout(this);
    auto* form = new QFormLayout();
    form->setSpacing(10);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // Вибір об'єкта нерухомості
    m_realEstateCombo = new QComboBox(this);
    m_realEstateCombo->addItem("— Оберіть об'єкт —", 0);
    for (const RealEstate& re : realEstates) {
        const QString settlement = settlementNames.value(re.settlementCode, "?");
        const QString label = QString("[%1] %2, %3 (%4)")
            .arg(re.id)
            .arg(settlement)
            .arg(re.address)
            .arg(toString(re.type));
        m_realEstateCombo->addItem(label, re.id);
    }
    form->addRow("Нерухомість:", m_realEstateCombo);

    // Ціна
    m_priceSpin = new QDoubleSpinBox(this);
    m_priceSpin->setRange(1.0, 99'999'999.0);
    m_priceSpin->setDecimals(0);
    m_priceSpin->setSingleStep(1000);
    m_priceSpin->setValue(50000);
    m_priceSpin->setSuffix(" грн");
    form->addRow("Ціна:", m_priceSpin);

    // Контакти продавця
    m_contactName = new QLineEdit(this);
    m_contactName->setPlaceholderText("Іваненко Іван Іванович");
    form->addRow("ПІБ продавця:", m_contactName);

    m_contactPhone = new QLineEdit(this);
    m_contactPhone->setPlaceholderText("+380 XX XXX XX XX");
    form->addRow("Телефон:", m_contactPhone);

    m_notes = new QLineEdit(this);
    m_notes->setPlaceholderText("Додаткові примітки...");
    form->addRow("Примітки:", m_notes);

    root->addLayout(form);

    auto* btns = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btns->button(QDialogButtonBox::Ok)->setText("Зберегти");
    btns->button(QDialogButtonBox::Cancel)->setText("Скасувати");
    root->addWidget(btns);

    connect(btns, &QDialogButtonBox::accepted, this, &CreateOfferDialog::onAccept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

Offer CreateOfferDialog::result() const { return m_result; }

void CreateOfferDialog::onAccept()
{
    if (m_realEstateCombo->currentData().toInt() <= 0) {
        QMessageBox::warning(this, "Помилка", "Оберіть об'єкт нерухомості.");
        return;
    }
    if (m_contactName->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть ПІБ продавця.");
        return;
    }
    if (m_contactPhone->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть телефон продавця.");
        return;
    }

    m_result.realEstateId = m_realEstateCombo->currentData().toInt();
    m_result.price        = m_priceSpin->value();
    m_result.contactName  = m_contactName->text().trimmed();
    m_result.contactPhone = m_contactPhone->text().trimmed();
    m_result.notes        = m_notes->text().trimmed();

    accept();
}