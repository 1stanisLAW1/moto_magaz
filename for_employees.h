#ifndef FOR_EMPLOYEES_H
#define FOR_EMPLOYEES_H

#include "qboxlayout.h"
#include "qlabel.h"
#include "qpushbutton.h"
#include "qtabwidget.h"
#include <QWidget>

namespace Ui {
class for_employees;
}

class for_employees : public QWidget
{
    Q_OBJECT

public:
    explicit for_employees(QWidget *parent = nullptr);
    ~for_employees();

private:
    Ui::for_employees *ui;
    QWidget* catalog_widget;
    QWidget* kassa_widget;
    QWidget* kassa_container;
    QVBoxLayout* mainLayout;
    QWidget* sklad_widget;
    QWidget* korzina_widget = nullptr;
    QVector<QVector<QString>> vector_catalog = {{"Мотоциклы","Мотоциклы внедорожные","Мотоциклы дорожные"},
                                                {"Питбайки","KAYO","JHL"},
                                                {"Скутеры","ZONTES","CYCLONE"},
                                                {"Квадрициклы","KAYO"},
                                                {"Гусеничные комплекты","Гусеничные комплекты"},
                                                {"Экипировка","Шлемы","Защита","Куртки","Брюки","Мотоботы","Перчатки","Жилеты светоотражающие"}};


    QVector<QString>li = {"Название ","Кол-во ","Цена "};
    QList<QList<QString>> korzina_list;
    QLabel* lbl_price;
    QTabWidget* main_tabwidget;
    QString type_;
    QVector<QVector<QString>> vector_filter_list;
    bool filter = false;
    QString categori_current;

private slots:
    void catalog(QString type);
    QWidget* catalog_main();
    void clear_widget(QWidget*);
    void clearLayout(QLayout* layout);
    QWidget* catalog_set(QString type);
    QPushButton* create_btn(const QStringList &widgetData);
    QWidget * update_korzina_widget();
    QWidget* create_korzina_content_widget();
    void update_korzina_content();
    void info_message(QString);
    QWidget* sklad_widget_();
    QWidget* catalog_set_filter();
    QWidget* kassa_widg();
    void updateKassaWidget();
    int findKassaTabIndex();
signals:
    void goBack();


};

#endif // FOR_EMPLOYEES_H
