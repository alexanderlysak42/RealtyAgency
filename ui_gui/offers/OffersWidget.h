#pragma once

#include <QtWidgets/QWidget>

class OffersRepository;
class RealEstatesRepository;
class SettlementsRepository;
class DemandsRepository;
class OffersTableModel;

class QTableView;
class QPushButton;

class OffersWidget : public QWidget {
    Q_OBJECT

public:
    explicit OffersWidget(
        const OffersRepository&      offersRepo,
        const RealEstatesRepository& realEstatesRepo,
        const SettlementsRepository& settlementsRepo,
        const DemandsRepository&     demandsRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();
    void onCreate();
    void onDelete();
    void onFindBuyers();

private:
    const OffersRepository&      m_offersRepo;
    const RealEstatesRepository& m_realEstatesRepo;
    const SettlementsRepository& m_settlementsRepo;
    const DemandsRepository&     m_demandsRepo;

    QTableView*       m_table         = nullptr;
    QPushButton*      m_refreshBtn    = nullptr;
    QPushButton*      m_createBtn     = nullptr;
    QPushButton*      m_deleteBtn     = nullptr;
    QPushButton*      m_findBuyersBtn = nullptr;
    OffersTableModel* m_model         = nullptr;
};