#pragma once

#include <QDialog>
#include <QVector>
#include "core/models/Offer.h"
#include "core/models/RealEstate.h"
#include "core/models/Settlement.h"

class QComboBox;
class QLineEdit;
class QDoubleSpinBox;

class CreateOfferDialog : public QDialog {
    Q_OBJECT

public:
    explicit CreateOfferDialog(
        const QVector<RealEstate>& realEstates,
        const QHash<QString, QString>& settlementNames,
        QWidget* parent = nullptr
    );

    [[nodiscard]] Offer result() const;

private slots:
    void onAccept();

private:
    QComboBox*      m_realEstateCombo = nullptr;
    QDoubleSpinBox* m_priceSpin       = nullptr;
    QLineEdit*      m_contactName     = nullptr;
    QLineEdit*      m_contactPhone    = nullptr;
    QLineEdit*      m_notes           = nullptr;

    Offer m_result;
};