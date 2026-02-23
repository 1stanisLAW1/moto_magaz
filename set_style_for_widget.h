#ifndef SET_STYLE_FOR_WIDGET_H
#define SET_STYLE_FOR_WIDGET_H

#include "qboxlayout.h"
#include "qwidget.h"
class set_style_for_widget
{
public:
    set_style_for_widget();
    QWidget* style_wid(QWidget* w);
    QVBoxLayout* style_layout(QVBoxLayout* l);
};

#endif // SET_STYLE_FOR_WIDGET_H
