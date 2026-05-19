#pragma once

#include <QDialog>
#include <QVector>
#include "core/models/RealEstate.h"
#include "core/models/Region.h"
#include "core/models/District.h"
#include "core/models/TerritorialCommunity.h"
#include "core/models/Settlement.h"

class QComboBox;
class QLineEdit;
class QDoubleSpinBox;
class QSpinBox;
class QTextEdit;
class QLabel;

class CreateRealEstateDialog : public QDialog {
    Q_OBJECT

public:
    explicit CreateRealEstateDialog(
        const QVector<Region>&              regions,
        const QVector<District>&            districts,
        const QVector<TerritorialCommunity>& communities,
        const QVector<Settlement>&          settlements,
        QWidget* parent = nullptr
    );

    [[nodiscard]] RealEstate result() const;

private slots:
    void onTypeChanged();
    void onRegionChanged();
    void onDistrictChanged();
    void onCommunityChanged();
    void onAccept();

private:
    void populateDistricts(const QString& regionCode);
    void populateCommunities(const QString& districtCode);
    void populateSettlements(const QString& communityCode);

    // вихідні дані
    const QVector<Region>&               m_regions;
    const QVector<District>&             m_districts;
    const QVector<TerritorialCommunity>& m_communities;
    const QVector<Settlement>&           m_settlements;

    // каскадні комбобокси
    QComboBox* m_regionCombo    = nullptr;
    QComboBox* m_districtCombo  = nullptr;
    QComboBox* m_communityCombo = nullptr;
    QComboBox* m_settlementCombo = nullptr;

    // тип та характеристики
    QComboBox*      m_typeCombo    = nullptr;
    QLineEdit*      m_addressEdit  = nullptr;
    QSpinBox*       m_roomsSpin    = nullptr;
    QDoubleSpinBox* m_areaSpin     = nullptr;
    QDoubleSpinBox* m_landAreaSpin = nullptr;
    QTextEdit*      m_descEdit     = nullptr;

    QLabel* m_roomsLabel    = nullptr;
    QLabel* m_areaLabel     = nullptr;
    QLabel* m_landAreaLabel = nullptr;

    RealEstate m_result;
};