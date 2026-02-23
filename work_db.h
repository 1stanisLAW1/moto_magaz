#ifndef WORK_DB_H
#define WORK_DB_H

#include "qcontainerfwd.h"
#include <QtSql>

class work_db
{
public:
    work_db();
    ~work_db();
    bool registration_work(QStringList list);
    QString avtorization_work(QStringList list);
    QVector<QVector<QString>> get_list_catalog(QString str);
    void history_buy(QList<QList<QString>> lis);
    void edit_table_catalog(QList<QList<QString>> lis);
    QVector<QVector<QString>> get_list();
    QList<QList<QString>> edit_list(QList<QList<QString>> lis);
    QVector<QVector<QString>> get_list_adress();
    QVector<QVector<QString>> get_list_kassa();
    QVector<QVector<QString>> list_users();
    void edit_table_us(QList<QString> lis);
    void open_info(QString);

private:
    QSqlDatabase DB_Connect;
};

#endif // WORK_DB_H
