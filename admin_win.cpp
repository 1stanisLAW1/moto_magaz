#include "admin_win.h"
#include "for_employees.h"
#include "qboxlayout.h"
#include "qmessagebox.h"
#include "qpushbutton.h"
#include "qscrollarea.h"
#include "set_style_for_widget.h"
#include "ui_admin_win.h"
#include "work_db.h"

admin_win::admin_win(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::admin_win)
{
    ui->setupUi(this);

    QVBoxLayout* main_layout = start_layout();
    this->setLayout(main_layout);

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_layout(main_layout);
}

admin_win::~admin_win()
{
    delete ui;
}

QVBoxLayout* admin_win::start_layout()
{

    QVBoxLayout* main_layout = new QVBoxLayout();
    QPushButton* btn_us = new QPushButton("Пользователи");
    QPushButton* entry_employess = new QPushButton("Как обычный сотрудник");

    connect(btn_us,&QPushButton::clicked,this,[=]{
        us_page();
    });

    connect(entry_employess,&QPushButton::clicked,this,[=]{

        QString executablePath = QCoreApplication::applicationDirPath();
        QString filePath = executablePath + "/../resourses/ic.ico";
        QIcon icon(filePath);

        for_employees* fe = new for_employees();
        fe->setWindowTitle("Мото-сити");
        fe->resize(1500,900);
        fe->setWindowIcon(icon);
        fe->show();

        this->close();
    });

    main_layout->addWidget(btn_us);
    main_layout->addWidget(entry_employess);

    return main_layout;
}

void admin_win::us_page()
{
    work_db* wdb = new work_db();
    QVector<QVector<QString> > vect  = wdb->list_users();

    QLayout* currentLayout = this->layout();
    if (currentLayout) {

        QLayoutItem* item;
        while ((item = currentLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->deleteLater();
            }
            delete item;
        }
        delete currentLayout;
    }

    QWidget* containerWidget = new QWidget();
    QVBoxLayout* containerLayout = new QVBoxLayout(containerWidget);

    QLabel* titleLabel = new QLabel("Пользователи");
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(24);
    titleLabel->setFont(titleFont);
    containerLayout->addWidget(titleLabel);

    QStringList tags = {"Логин: ", "Пароль: ", "Ф.И.О: ", "Роль: "};

    for(int a = 0; a < vect.size(); a++){
        QVector<QString> v = vect.at(a);
        QString buttonText;

        int minSize = qMin(tags.size(), v.size());
        for(int i = 0; i < minSize; i++){
            buttonText += tags.at(i) + v.at(i);
            if(i < minSize - 1) buttonText += "\n";
        }
        for(int i = minSize; i < v.size(); i++){
            buttonText += "\n" + v.at(i);
        }

        QPushButton* button = new QPushButton(buttonText);
        button->setStyleSheet("QPushButton { text-align: left; padding: 10px; min-height: 60px; }");
        containerLayout->addWidget(button);

        connect(button, &QPushButton::clicked, this, [=](){
            QString fio = v.size() >= 3 ? v.at(2) : (v.isEmpty() ? "Неизвестный" : v.first());

            QMessageBox::StandardButton reply = QMessageBox::question(
                this, "Подтверждение",
                QString("Выдать права Администратора пользователю:\n%1?").arg(fio),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

            if(reply == QMessageBox::Yes) {
                if(v.at(3) == "Администратор"){
                    QMessageBox::warning(this, "Ошибка",
                                         "Этот пользователь уже является администратором!");
                    return;
                }
                wdb->edit_table_us(v);
                us_page();
            }
        });
    }

    containerLayout->addStretch();

    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(containerWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(scrollArea);
    this->setLayout(mainLayout);
}
