#include "registration_wind.h"
#include "for_employees.h"
#include "mainwindow.h"
#include "qboxlayout.h"
#include "qlabel.h"
#include "qmessagebox.h"
#include "set_style_for_widget.h"
#include "ui_registration_wind.h"
#include "work_db.h"

registration_wind::registration_wind(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::registration_wind)
{
    ui->setupUi(this);

    login_edit = new QLineEdit();
    password_edit = new QLineEdit();
    QLabel* lbl_password = new QLabel("Пароль");
    QLabel* lbl_login = new QLabel("Логин");
    QLabel* lbl_combo_box= new QLabel("Ф.И.О");
    fio_edit = new QLineEdit();
    btn_registration = new QPushButton("Зарегистрироваться");
    btn_back = new QPushButton("Назад");

    QVBoxLayout* main_layout = new QVBoxLayout();
    QVBoxLayout* for_line_edit_layout = new QVBoxLayout();
    QHBoxLayout* check_layout = new QHBoxLayout();
    QHBoxLayout* btn_layout = new QHBoxLayout();

    for_line_edit_layout->addWidget(lbl_login);
    for_line_edit_layout->addWidget(login_edit);
    for_line_edit_layout->addWidget(lbl_password);
    for_line_edit_layout->addWidget(password_edit);
    for_line_edit_layout->addWidget(lbl_combo_box);
    for_line_edit_layout->addWidget(fio_edit);

    btn_layout->addWidget(btn_back);
    btn_layout->addWidget(btn_registration);

    main_layout->addLayout(for_line_edit_layout);
    main_layout->addLayout(check_layout);
    main_layout->addLayout(btn_layout);

    this->setLayout(main_layout);

    connect(btn_back,&QPushButton::clicked,this,[=]{
        QString executablePath = QCoreApplication::applicationDirPath();
        QString filePath = executablePath + "/../resourses/ic.ico";
        QIcon icon(filePath);

        MainWindow*mw = new MainWindow();
        mw->setWindowTitle("Мото-сити");
        mw->resize(250,300);
        mw->setWindowIcon(icon);
        mw->show();
        this->close();
    });

    connect(btn_registration,&QPushButton::clicked,this,[=]{
        if(login_edit->text() == "" || password_edit->text()=="" || fio_edit->text()==""){
            error_message("Заполните все поля");
            return;
        }

        QStringList list = {login_edit->text(),password_edit->text(),fio_edit->text()};

        work_db* wdb = new work_db();
        bool check_registr = wdb->registration_work(list);
        if(check_registr == false){
            return;
        }else{
            QString executablePath = QCoreApplication::applicationDirPath();
            QString filePath = executablePath + "/../resourses/ic.ico";
            QIcon icon(filePath);

            for_employees* fe = new for_employees();
            fe->setWindowTitle("Мото-сити");
            fe->resize(1500,900);
            fe->setWindowIcon(icon);
            fe->show();

            this->close();
        }

        list.clear();
    });

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_layout(main_layout);

}

registration_wind::~registration_wind()
{
    delete ui;
}

void registration_wind::error_message(QString mess_er)
{
    QMessageBox* errorMessageBox  = new QMessageBox();
    errorMessageBox ->setWindowTitle("Ошибка");
    errorMessageBox ->setText(mess_er);
    errorMessageBox->setStyleSheet("{ background-color: darkgray;");
    errorMessageBox->show();
}
