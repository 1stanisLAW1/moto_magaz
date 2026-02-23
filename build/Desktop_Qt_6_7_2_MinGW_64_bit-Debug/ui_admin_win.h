/********************************************************************************
** Form generated from reading UI file 'admin_win.ui'
**
** Created by: Qt User Interface Compiler version 6.7.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMIN_WIN_H
#define UI_ADMIN_WIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_admin_win
{
public:

    void setupUi(QWidget *admin_win)
    {
        if (admin_win->objectName().isEmpty())
            admin_win->setObjectName("admin_win");
        admin_win->resize(400, 300);

        retranslateUi(admin_win);

        QMetaObject::connectSlotsByName(admin_win);
    } // setupUi

    void retranslateUi(QWidget *admin_win)
    {
        admin_win->setWindowTitle(QCoreApplication::translate("admin_win", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class admin_win: public Ui_admin_win {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMIN_WIN_H
