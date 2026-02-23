/********************************************************************************
** Form generated from reading UI file 'registration_wind.ui'
**
** Created by: Qt User Interface Compiler version 6.7.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTRATION_WIND_H
#define UI_REGISTRATION_WIND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_registration_wind
{
public:

    void setupUi(QWidget *registration_wind)
    {
        if (registration_wind->objectName().isEmpty())
            registration_wind->setObjectName("registration_wind");
        registration_wind->resize(400, 300);

        retranslateUi(registration_wind);

        QMetaObject::connectSlotsByName(registration_wind);
    } // setupUi

    void retranslateUi(QWidget *registration_wind)
    {
        registration_wind->setWindowTitle(QCoreApplication::translate("registration_wind", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class registration_wind: public Ui_registration_wind {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTRATION_WIND_H
