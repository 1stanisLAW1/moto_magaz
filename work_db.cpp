#include "work_db.h"
#include "info_class.h"
#include "qdebug.h"

#include <QMessageBox>

work_db::work_db() {

    DB_Connect = QSqlDatabase::addDatabase("QSQLITE");
    DB_Connect.setDatabaseName(QCoreApplication::applicationDirPath()+"/../database/db_magaxine_moto.db");
    if(!DB_Connect.open()){
        QMessageBox::warning(0,"Ошибка",DB_Connect.lastError().text());
    }
}

work_db::~work_db()
{
    DB_Connect.close();
}

bool work_db::registration_work(QStringList list)
{
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return false;
    }

    QSqlQuery QID(DB_Connect);

    QID.prepare("INSERT INTO Employees(Login,Password,FIO,Role) VALUES(:Login,:Password,:FIO,:Role)");
    QID.bindValue(":Login",list.at(0));
    QID.bindValue(":Password",list.at(1));
    QID.bindValue(":FIO",list.at(2));
    QID.bindValue(":Role","Сотрудник");

    if (!QID.exec()) {
        qDebug()<<QID.lastError();
        QMessageBox::warning(0,"Ошибка!","Не удалось зарегистрировать пользователя.");
        return false;
    }

    DB_Connect.close();

    QMessageBox::information(0,"Успех!","Пользователь успешно зарегистрирован!");
    return true;
}

QString work_db::avtorization_work(QStringList list)
{
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return "";
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT FIO, Role FROM Employees WHERE Login = :login AND Password = :password");
    query.bindValue(":login", list.at(0));
    query.bindValue(":password", list.at(1));

    if (!query.exec()) {
        QMessageBox::warning(0,"Ошибка!","Ошибка выполнения запроса.");
        return "";
    }

    if (query.next()) {
        QString name = query.value(0).toString();
        QMessageBox::information(0,"Успех!","Добро пожаловать, " + name + "!");
    }else{
        QMessageBox::warning(0,"Ошибка!","Неверный логин или пароль.");
        return "";
    }
    return query.value(1).toString();
}

QVector<QVector<QString>> work_db::get_list_catalog(QString type)
{
    QVector<QVector<QString> > vect;
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return vect;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT Name_tov, count, price FROM catalog WHERE type = :type");
    query.bindValue(":type", type);

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return vect;
    }

    while (query.next()) {
        QVector<QString> row;
        row.append(query.value(0).toString());
        row.append(query.value(1).toString());
        row.append(query.value(2).toString());

        vect.append(row);
    }

    DB_Connect.close();

    return vect;
}

void work_db::history_buy(QList<QList<QString> > list)
{
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0, "Ошибка!", "Не удалось подключиться к базе данных!");
        return;
    }

    QDate dat = QDate::currentDate();

    QSqlQuery QID(DB_Connect);

    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).size() >= 3) {
            QString name = list.at(i).at(0);
            QString count = list.at(i).at(1);
            QString price = list.at(i).at(2);

            QString queryStr = "INSERT INTO kassa_table(name, cout, price, date) VALUES(?, ?, ?, ?)";

            if (!QID.prepare(queryStr)) {
                QMessageBox::warning(0, "Ошибка!", "Ошибка подготовки запроса: " + QID.lastError().text());
                DB_Connect.close();
                return;
            }

            QID.addBindValue(name);
            QID.addBindValue(count);
            QID.addBindValue(price);
            QID.addBindValue(dat);

            if (!QID.exec()) {
                QMessageBox::warning(0, "Ошибка!", "Не удалось добавить запись в базу данных: " + QID.lastError().text());
                DB_Connect.close();
                return;
            }
        }
    }

    DB_Connect.close();
    QMessageBox::information(0, "Успех!", "Данные успешно добавлены!");
}

void work_db::edit_table_catalog(QList<QList<QString> > lis)
{
    QList<QList<QString>> list_full = get_list();

    QList<QList<QString>> korzina_list = edit_list(lis);

    QHash<QString, int> korzina_map;
    for(const QList<QString> &item : korzina_list) {
        if(item.size() >= 2) {
            korzina_map[item[0]] = item[1].toInt();
        }
    }

    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return;
    }

    for(const QList<QString> &db_item : list_full) {
        if(db_item.size() >= 3) {
            QString name = db_item[0];
            int current_count = db_item[1].toInt();

            if(korzina_map.contains(name)) {
                int korzina_count = korzina_map[name];
                int new_count = current_count - korzina_count;

                if(new_count < 0) {
                    new_count = 0;
                }

                QSqlQuery query;
                query.prepare("UPDATE catalog SET count = :count WHERE Name_tov = :name");
                query.bindValue(":count", QString::number(new_count));
                query.bindValue(":name", name);

                if(!query.exec()) {
                    qDebug() << "Ошибка обновления товара" << name << ":" << query.lastError().text();
                    QMessageBox::warning(0,"Ошибка обновления товара!",name + ":" + query.lastError().text());
                } else {
                }
            }
        }
    }

    DB_Connect.close();

}

QList<QList<QString> > work_db::get_list()
{
    QList<QList<QString> > vect;

    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return vect;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT Name_tov, count, price FROM catalog");

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return vect;
    }

    while (query.next()) {
        QVector<QString> row;
        row.append(query.value(0).toString());
        row.append(query.value(1).toString());
        row.append(query.value(2).toString());

        vect.append(row);
    }

    DB_Connect.close();

    return vect;
}

QList<QList<QString> > work_db::edit_list(QList<QList<QString> > lis)
{
    QHash<QString, QPair<int, QString>> groupedData;

    for(int i = 0; i < lis.size(); i++) {
        if(lis[i].size() >= 3) {
            QString name = lis[i][0]; // Название товара
            QString price = lis[i][2]; // Цена

            // Если товар уже есть в хеше, увеличиваем счетчик записей
            if(groupedData.contains(name)) {
                groupedData[name].first += 1; // Увеличиваем на 1, а не добавляем count
            }
            // Если товара нет в хеше, создаем новую запись
            else {
                // Здесь count из исходных данных не используем, начинаем с 1
                groupedData[name] = QPair<int, QString>(1, price);
            }
        }
    }

    // Преобразуем хеш-таблицу обратно в список списков
    QList<QList<QString>> result;
    QHashIterator<QString, QPair<int, QString>> it(groupedData);

    while(it.hasNext()) {
        it.next();
        QList<QString> row;
        row.append(it.key()); // Название товара
        row.append(QString::number(it.value().first)); // Количество записей (не сумма!)
        row.append(it.value().second); // Цена
        result.append(row);
    }

    return result;
}

QVector<QVector<QString>> work_db::get_list_adress()
{
    QVector<QVector<QString> > vect;
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return vect;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT adress_name, type, num_phone,schedule_work FROM adress_sklad");

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return vect;
    }

    while (query.next()) {
        QVector<QString> row;
        row.append(query.value(0).toString());
        row.append(query.value(1).toString());
        row.append(query.value(2).toString());
        row.append(query.value(3).toString());

        vect.append(row);
    }

    DB_Connect.close();

    return vect;
}

QVector<QVector<QString> > work_db::get_list_kassa()
{
    QVector<QVector<QString> > vect;
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return vect;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT name, cout, price, date FROM kassa_table");;

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return vect;
    }

    while (query.next()) {
        QVector<QString> row;
        row.append(query.value(0).toString());
        row.append(query.value(1).toString());
        row.append(query.value(2).toString());
        row.append(query.value(3).toString());

        vect.append(row);
    }

    DB_Connect.close();

    return vect;
}

QVector<QVector<QString> > work_db::list_users()
{
    QVector<QVector<QString> > vect;
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return vect;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT Login, Password, FIO, Role FROM Employees");;

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return vect;
    }

    while (query.next()) {
        QVector<QString> row;
        row.append(query.value(0).toString());
        row.append(query.value(1).toString());
        row.append(query.value(2).toString());
        row.append(query.value(3).toString());

        vect.append(row);
    }

    DB_Connect.close();

    return vect;
}

void work_db::edit_table_us(QList<QString> lis)
{
    if(lis.size() < 4) {
        QMessageBox::warning(0, "Ошибка!", "Недостаточно данных для обновления пользователя!");
        return;
    }

    QString login = lis[0];
    QString password = lis[1];
    QString fio = lis[2];
    QString newRole = "Администратор";

    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0, "Ошибка!", "Не удалось подключиться к базе данных!");
        return;
    }

    QSqlQuery query;
    query.prepare("UPDATE Employees SET Role = :role WHERE Login = :login");
    query.bindValue(":role", newRole);
    query.bindValue(":login", login);

    if(!query.exec()) {
        qDebug() << "Ошибка обновления роли пользователя:" << login << ":" << query.lastError().text();
        QMessageBox::warning(0, "Ошибка!",
                             "Не удалось обновить роль пользователя " + login + "\n" +
                                 query.lastError().text());
    } else {
        if(query.numRowsAffected() > 0) {
            qDebug() << "Роль пользователя" << login << "успешно обновлена на 'Администратор'";
            QMessageBox::information(0, "Успех!",
                                     "Пользователю " + fio + " (" + login + ")\n" +
                                         "успешно предоставлены права Администратора!");
        } else {
            qDebug() << "Пользователь с логином" << login << "не найден в базе данных";
            QMessageBox::warning(0, "Внимание!",
                                 "Пользователь с логином " + login + " не найден!");
        }
    }

    DB_Connect.close();
}

void work_db::open_info(QString name)
{
    info_class* ic = new info_class();

    QStringList list_;
    list_.append(name);
    DB_Connect.open();
    if (!DB_Connect.isOpen()) {
        QMessageBox::warning(0,"Ошибка!","Не удалось подключиться к базе данных!");
        return;
    }

    QSqlQuery query(DB_Connect);
    query.prepare("SELECT cube, power, engine, capacity, weight FROM catalog WHERE Name_tov = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        QMessageBox::warning(0, "Ошибка запроса!", query.lastError().text());
        DB_Connect.close();
        return;
    }

    if (query.next()) {
        list_.append(query.value(0).toString());
        list_.append(query.value(1).toString());
        list_.append(query.value(2).toString());
        list_.append(query.value(3).toString());
        list_.append(query.value(4).toString());
    }

    DB_Connect.close();

    ic->open_dialog(list_);
}


