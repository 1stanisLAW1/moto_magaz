#ifndef WORK_FILE_H
#define WORK_FILE_H

#include "qcontainerfwd.h"
class work_file
{
public:
    work_file();
    void save_data(QStringList lis);
    QStringList load_data();
    void clear_file();
};

#endif // WORK_FILE_H
