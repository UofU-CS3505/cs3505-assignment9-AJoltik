#include "mainwindow.h"
#include <cstdlib>
#include <ctime>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    srand(static_cast<unsigned int>(time(nullptr)));
    Model m;
    MainWindow w(&m);
    w.show();
    return a.exec();

}
