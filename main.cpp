#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString executablePath = QCoreApplication::applicationDirPath();
    QString filePath = executablePath + "/../resourses/ic.ico";
    QIcon icon(filePath);

    MainWindow w;
    w.setWindowTitle("Мото-сити");
    w.resize(250,300);
    w.setWindowIcon(icon);
    w.show();
    return a.exec();
}
