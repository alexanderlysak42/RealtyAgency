#pragma once

#include <QDialog>
#include "core/models/Demand.h"

class QComboBox;
class QLineEdit;
class QDoubleSpinBox;
class QSpinBox;
class QCheckBox;

class CreateDemandDialog : public QDialog {
    Q_OBJECT

public:
    explicit CreateDemandDialog(QWidget* parent = nullptr);

    [[nodiscard]] Demand result() const;

private slots:
    void onTypeToggled(bool anyType) const;
    void onAccept();

private:
    QCheckBox*      m_anyType      = nullptr;
    QComboBox*      m_typeCombo    = nullptr;
    QSpinBox*       m_minRooms     = nullptr;
    QSpinBox*       m_maxRooms     = nullptr;
    QDoubleSpinBox* m_minArea      = nullptr;
    QDoubleSpinBox* m_maxArea      = nullptr;
    QDoubleSpinBox* m_maxPrice     = nullptr;
    QLineEdit*      m_contactName  = nullptr;
    QLineEdit*      m_contactPhone = nullptr;
    QLineEdit*      m_notes        = nullptr;

    Demand m_result;
};