#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <model.h>
#include "Box2D/Box2D.h"
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Model* model, QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    Model* model;
    b2World world;
    b2Body* progressBarBody;
    b2Body* minBody;
    b2Body* maxBody;
    QTimer timer;
    bool gravityDown = true;

    void updateProgressBar(int value, int max);

    void test();

public slots:
    void updateWorld();
};
#endif // MAINWINDOW_H
