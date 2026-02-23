#include "info_class.h"
#include "qapplication.h"
#include "qboxlayout.h"
#include "qdialog.h"
#include "qlabel.h"
#include "set_style_for_widget.h"

info_class::info_class() {

}

void info_class::open_dialog(QStringList list)
{
    QDialog* dialog = new QDialog();

    QVBoxLayout* main_layout = new QVBoxLayout();

    for(int a = 0;a<list.size();a++){
        if(list.at(a) == ""){
            QLabel* lbl = new QLabel();
            lbl->setText(list_type.at(a) + "нет данных");
            main_layout->addWidget(lbl);
        }else{
            QLabel* lbl = new QLabel();
            lbl->setText(list_type.at(a) + list.at(a));
            main_layout->addWidget(lbl);
        }
    }

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_wid(dialog);


    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../resourses/ic.ico";
    QIcon icon(filePath);

    dialog->setWindowTitle("Мото-сити");
    dialog->resize(500,400);
    dialog->setWindowIcon(icon);
    dialog->show();

    dialog->setLayout(main_layout);
}

void info_class::open_dialog_1(QString name)
{
    QDialog* dialog = new QDialog();

    QVBoxLayout* main_layout = new QVBoxLayout();

        if(name == ""){
            QLabel* lbl = new QLabel();
            lbl->setText("Название:       нет данных");
            main_layout->addWidget(lbl);
        }else{
            QLabel* lbl = new QLabel();
            lbl->setText("Название:       " + name);
            main_layout->addWidget(lbl);
        }

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_wid(dialog);


    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../resourses/ic.ico";
    QIcon icon(filePath);

    dialog->setWindowTitle("Мото-сити");
    dialog->resize(500,400);
    dialog->setWindowIcon(icon);
    dialog->show();

    dialog->setLayout(main_layout);
}

