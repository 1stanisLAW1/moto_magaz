#ifndef ADMIN_WIN_H
#define ADMIN_WIN_H

#include "qboxlayout.h"
#include <QWidget>

namespace Ui {
class admin_win;
}

class admin_win : public QWidget
{
    Q_OBJECT

public:
    explicit admin_win(QWidget *parent = nullptr);
    ~admin_win();

private:
    Ui::admin_win *ui;

private slots:
    QVBoxLayout* start_layout();
    void us_page();
};

#endif // ADMIN_WIN_H
