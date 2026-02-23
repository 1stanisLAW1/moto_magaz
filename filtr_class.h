#ifndef FILTR_CLASS_H
#define FILTR_CLASS_H

#include<QString>
class filtr_class
{
public:
    filtr_class();
    QVector<QVector<QString>>filtr(QVector<QVector<QString>>, QString min,QString max);
};

#endif // FILTR_CLASS_H
