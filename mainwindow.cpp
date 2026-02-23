#include "mainwindow.h"
#include "admin_win.h"
#include "for_employees.h"
#include "registration_wind.h"
#include "set_style_for_widget.h"
#include "ui_mainwindow.h"
#include "work_db.h"
#include "work_file.h"

#include <QMessageBox>
#include <QVBoxLayout>
#include <Qlabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    login_edit = new QLineEdit();
    password_edit = new QLineEdit();
    QLabel* lbl_password = new QLabel("Пароль");
    QLabel* lbl_login = new QLabel("Логин");
    QLabel* lbl_check_box= new QLabel("Запомнить меня");

    lbl_password->setMinimumSize(250,20);
    lbl_password->setMaximumSize(250,20);
    lbl_login->setMinimumSize(250,20);
    lbl_login->setMaximumSize(250,20);
    lbl_check_box->setMinimumSize(100,20);
    lbl_check_box->setMaximumSize(100,20);

    btn_registration = new QPushButton("Зарегистрироваться");
    btn_avtoriz = new QPushButton("Войти");
    data_save = new QCheckBox();

    QVBoxLayout* main_layout = new QVBoxLayout();
    QVBoxLayout* for_line_edit_layout = new QVBoxLayout();
    QHBoxLayout* check_layout = new QHBoxLayout();
    QHBoxLayout* btn_layout = new QHBoxLayout();

    for_line_edit_layout->addWidget(lbl_login);
    for_line_edit_layout->addWidget(login_edit);
    for_line_edit_layout->addWidget(lbl_password);
    for_line_edit_layout->addWidget(password_edit);

    check_layout->addWidget(data_save);
    check_layout->addWidget(lbl_check_box);

    btn_layout->addWidget(btn_avtoriz);
    btn_layout->addWidget(btn_registration);

    main_layout->addLayout(for_line_edit_layout);
    main_layout->addLayout(check_layout);
    main_layout->addLayout(btn_layout);

    ui->centralwidget->setLayout(main_layout);

    connect(btn_registration,&QPushButton::clicked,this,[=]{
        QString executablePath = QCoreApplication::applicationDirPath();
        QString filePath = executablePath + "/../resourses/ic.ico";
        QIcon icon(filePath);

        registration_wind* reg = new registration_wind();
        reg->setWindowTitle("Мото-сити");
        reg->resize(250,300);
        reg->setWindowIcon(icon);
        reg->show();
        this->close();
    });

    //вход
    connect(btn_avtoriz,&QPushButton::clicked,this,[=]{

        if(login_edit->text() == "" || password_edit->text()==""){
            error_message("Заполните все поля");
            return;
        }

        lis = {login_edit->text(),password_edit->text()};

        work_file* wf = new work_file();
        work_db* wdb = new work_db();
        if(data_save->checkState() == Qt::Unchecked){
            wf->clear_file();
        }else{
            wf->save_data(lis);
        }

        QString check_registr = wdb->avtorization_work(lis);
        lis.clear();
        if(check_registr == ""){
            return;
        }else if(check_registr == "Сотрудник"){

            QString executablePath = QCoreApplication::applicationDirPath();
            QString filePath = executablePath + "/../resourses/ic.ico";
            QIcon icon(filePath);

            for_employees* fe = new for_employees();
            fe->setWindowTitle("Мото-сити");
            fe->resize(1500,900);
            fe->setWindowIcon(icon);
            fe->show();

            this->close();
        }else if(check_registr == "Администратор"){
            QString executablePath = QCoreApplication::applicationDirPath();
            QString filePath = executablePath + "/../resourses/ic.ico";
            QIcon icon(filePath);

            admin_win* fe = new admin_win();
            fe->setWindowTitle("Мото-сити");
            fe->resize(250,300);
            fe->setWindowIcon(icon);
            fe->show();

            this->close();
        }
        else{
            error_message("Не известная роль");
        }
    });
    //загрузка данных
    work_file* wf = new work_file();
    QStringList list = wf->load_data();
    if(list.isEmpty()){
        data_save->setCheckState(Qt::Unchecked);
        wf->clear_file();
    }else{
        login_edit->setText(list.at(0));
        password_edit->setText(list.at(1));
        data_save->setCheckState(Qt::Checked);
        wf->clear_file();
    }

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_wid(ui->centralwidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::error_message(QString mess_er)
{
    QMessageBox* errorMessageBox  = new QMessageBox();
    errorMessageBox ->setWindowTitle("Ошибка");
    errorMessageBox ->setText(mess_er);
    errorMessageBox->setStyleSheet("{ background-color: darkgray;");
    errorMessageBox->show();
}
