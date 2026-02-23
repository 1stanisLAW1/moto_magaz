#include "set_style_for_widget.h"

set_style_for_widget::set_style_for_widget() {}

QWidget *set_style_for_widget::style_wid(QWidget* w)
{
    if (!w) return w;

    w->setStyleSheet("background-color: #C0C0C0;");

    QList<QWidget*> allWidgets = w->findChildren<QWidget*>();
    foreach(QWidget* child, allWidgets) {
        child->setStyleSheet("background-color: #C0C0C0; border: 1px solid darkgray;");
    }

    return w;
}

QVBoxLayout *set_style_for_widget::style_layout(QVBoxLayout *l)
{
    if (!l || !l->parent()) return l;

    QWidget* parentWidget = qobject_cast<QWidget*>(l->parent());
    if (parentWidget) {
        parentWidget->setStyleSheet("QWidget { background-color: #C0C0C0; border: 1px solid darkgray;}");
    }

    return l;
}
