#pragma once
#include <QStyledItemDelegate>
#include <QPainter>
#include <QApplication>
#include <QCursor>

class TerritorialCommunityRealEstatesLinkDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit TerritorialCommunityRealEstatesLinkDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QStyledItemDelegate::paint(painter, option, index);

        painter->save();
        painter->setPen(QColor("#1a73e8"));

        QFont font = option.font;
        font.setUnderline(true);
        painter->setFont(font);

        painter->drawText(option.rect, Qt::AlignLeft | Qt::AlignVCenter, "RealEstates");
        painter->restore();
    }

    bool editorEvent(QEvent* event, QAbstractItemModel* model, const QStyleOptionViewItem& option, const QModelIndex& index) override
    {
        if (event->type() == QEvent::MouseButtonRelease) {
            const QString territorialCommunityCode = index.data(Qt::UserRole).toString();
            emit linkClicked(territorialCommunityCode);
            return true;
        }
        return false;
    }

    signals:
        void linkClicked(const QString& territorialCommunityCode);
};