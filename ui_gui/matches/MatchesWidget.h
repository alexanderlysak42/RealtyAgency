#pragma once

#include <QtWidgets/QWidget>
#include "core/models/MatchResult.h"

class OffersRepository;
class DemandsRepository;
class RealEstatesRepository;
class SettlementsRepository;

class QTableView;
class QPushButton;
class QLabel;
class QLineEdit;
class QComboBox;
class QDoubleSpinBox;
class QSpinBox;
class MatchesTableModel;

class MatchesWidget : public QWidget {
    Q_OBJECT

public:
    explicit MatchesWidget(
        const OffersRepository&      offersRepo,
        const DemandsRepository&     demandsRepo,
        const RealEstatesRepository& realEstatesRepo,
        const SettlementsRepository& settlementsRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();
    void applyFilter();
    void resetFilter();

private:
    bool passesFilter(const MatchResult& r) const;

    const OffersRepository&      m_offersRepo;
    const DemandsRepository&     m_demandsRepo;
    const RealEstatesRepository& m_realEstatesRepo;
    const SettlementsRepository& m_settlementsRepo;

    QVector<MatchResult> m_allMatches;

    QTableView*        m_table       = nullptr;
    QPushButton*       m_refreshBtn  = nullptr;
    QPushButton*       m_searchBtn   = nullptr;
    QPushButton*       m_resetBtn    = nullptr;
    QLabel*            m_countLabel  = nullptr;
    MatchesTableModel* m_model       = nullptr;

    QComboBox*      m_typeFilter     = nullptr;
    QDoubleSpinBox* m_maxPriceFilter = nullptr;
    QSpinBox*       m_minRoomsFilter = nullptr;
    QSpinBox*       m_maxRoomsFilter = nullptr;
    QLineEdit*      m_addressFilter  = nullptr;
};