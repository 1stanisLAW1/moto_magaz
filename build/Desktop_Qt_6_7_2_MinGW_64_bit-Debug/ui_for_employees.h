/********************************************************************************
** Form generated from reading UI file 'for_employees.ui'
**
** Created by: Qt User Interface Compiler version 6.7.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FOR_EMPLOYEES_H
#define UI_FOR_EMPLOYEES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_for_employees
{
public:

    void setupUi(QWidget *for_employees)
    {
        if (for_employees->objectName().isEmpty())
            for_employees->setObjectName("for_employees");
        for_employees->resize(400, 300);

        retranslateUi(for_employees);

        QMetaObject::connectSlotsByName(for_employees);
    } // setupUi

    void retranslateUi(QWidget *for_employees)
    {
        for_employees->setWindowTitle(QCoreApplication::translate("for_employees", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class for_employees: public Ui_for_employees {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FOR_EMPLOYEES_H
