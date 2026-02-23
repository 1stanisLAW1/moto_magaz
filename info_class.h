#ifndef INFO_CLASS_H
#define INFO_CLASS_H

#include "qobject.h"
class info_class
{
public:
    info_class();
public slots:
    void open_dialog(QStringList list);
    void open_dialog_1(QString name);
private:
    QStringList list_type = {"Название:       ","Кубатура, куб.см:       ","Мощность, л.с.:       ","Двигатель:       "
                             ,"Емкость бака, л.:       ","Вес, кг:       "};
private slots:
};

#endif // INFO_CLASS_H
