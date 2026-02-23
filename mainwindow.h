#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QLineEdit* login_edit;
    QLineEdit* password_edit;
    QPushButton* btn_registration;
    QPushButton* btn_avtoriz;
    QCheckBox* data_save;
    void error_message(QString);
    QStringList lis;
};
#endif // MAINWINDOW_H
