#include "mainwindow.h"
#include <QDir>
#include <QCoreApplication>

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QDir::setCurrent(QCoreApplication::applicationDirPath());
    MainWindow w;
    w.resize(1280,720);
    w.show();
    return a.exec();
}
