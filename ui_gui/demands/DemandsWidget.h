#pragma once

#include <QtWidgets/QWidget>

class DemandsRepository;
class OffersRepository;
class RealEstatesRepository;
class SettlementsRepository;
class DemandsTableModel;

class QTableView;
class QPushButton;

class DemandsWidget : public QWidget {
    Q_OBJECT

public:
    explicit DemandsWidget(
        const DemandsRepository&     demandsRepo,
        const OffersRepository&      offersRepo,
        const RealEstatesRepository& realEstatesRepo,
        const SettlementsRepository& settlementsRepo,
        QWidget* parent = nullptr
    );

private slots:
    void reload();
    void onCreate();
    void onDelete();
    void onFindOffers();

private:
    const DemandsRepository&     m_demandsRepo;
    const OffersRepository&      m_offersRepo;
    const RealEstatesRepository& m_realEstatesRepo;
    const SettlementsRepository& m_settlementsRepo;

    QTableView*        m_table         = nullptr;
    QPushButton*       m_refreshBtn    = nullptr;
    QPushButton*       m_createBtn     = nullptr;
    QPushButton*       m_deleteBtn     = nullptr;
    QPushButton*       m_findOffersBtn = nullptr;
    DemandsTableModel* m_model         = nullptr;
};
