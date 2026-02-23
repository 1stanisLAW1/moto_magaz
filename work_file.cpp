#include "work_file.h"
#include "qdebug.h"
#include <QCoreApplication>
#include <QFile>
#include <QString>
#include <QStringList>

work_file::work_file() {}

void work_file::save_data(QStringList lis)
{
    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../config/save_data.txt";
    QFile file(filePath);

    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);

        for(int i = 0; i<lis.size();i++){
            stream<<lis.at(i)+"\n";
        }

        if (stream.status() != QTextStream::Ok) {
            qDebug() << "Ошибка записи данных: " << filePath << stream.status();
        }

        file.close();

        if (file.error() != QFile::NoError) {
            qDebug() << "Ошибка закрытия файла";
        }
    } else {
        qDebug() << "Не удалось открыть файл для записи";
    }
}

QStringList work_file::load_data()
{
    QStringList dat;

    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../config/save_data.txt";

    QFile file(filePath);
    if (!file.exists() || file.size() == 0) {
        file.close();
        return dat;
    }

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);

        while (!stream.atEnd()) {
            QString line = stream.readLine().trimmed();
            if (line.isEmpty()) continue;

                QString value = line;
                dat.append(value);
        }

        file.close();

        return dat;
    } else {
        qDebug() << "Error: Не удалось открыть файл для чтения";
        return dat;
    }

    if(dat.isEmpty()){
        return dat;
    }else{
        return dat;
    }

}

void work_file::clear_file()
{
    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../config/save_data.txt";
    QFile file(filePath);


    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        file.close();
    } else {
        qDebug() << "Не удалось открыть файл для очистки";
        qDebug() << "Путь к файлу: " << filePath;
        qDebug() << "Ошибка: " << file.errorString();
    }
}
