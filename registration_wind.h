#ifndef REGISTRATION_WIND_H
#define REGISTRATION_WIND_H

#include "qlineedit.h"
#include "qpushbutton.h"
#include <QComboBox>
#include <QWidget>

namespace Ui {
class registration_wind;
}

class registration_wind : public QWidget
{
    Q_OBJECT

public:
    explicit registration_wind(QWidget *parent = nullptr);
    ~registration_wind();

private:
    Ui::registration_wind *ui;
    QLineEdit* login_edit;
    QLineEdit* password_edit;
    QLineEdit* fio_edit;
    QPushButton* btn_registration;
    QPushButton* btn_back;
    void error_message(QString);
};

#endif // REGISTRATION_WIND_H
