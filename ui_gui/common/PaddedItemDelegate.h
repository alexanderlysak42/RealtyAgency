#pragma once

#include <QStyledItemDelegate>
#include <QPainter>
#include <QApplication>

class PaddedItemDelegate : public QStyledItemDelegate
{
public:
    explicit PaddedItemDelegate(QObject* parent = nullptr): QStyledItemDelegate(parent) {}

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);

        painter->save();

        const QStyle* style = opt.widget ? opt.widget->style() : QApplication::style();
        style->drawPrimitive(QStyle::PE_PanelItemViewItem, &opt, painter, opt.widget);

        const QRect textRect = opt.rect.adjusted(10, 0, -10, 0);

        painter->setPen(opt.palette.color(QPalette::Text));
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, opt.text);

        painter->restore();
    }
};