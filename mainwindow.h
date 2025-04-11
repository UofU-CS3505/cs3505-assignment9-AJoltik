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
    b2World progressBarWorld; // World where simulated falling for the progress bar is performed.
    b2Body* progressBarBody; // dynamic box whose y position from simulated falling is used as the progress bar value.
    b2Body* progressBarBarrierBody; // static box used as a barrier stopping the dynamic body at the right spot.
    QTimer progressBarWorldUpdateTimer;
    int currentProgressBarValue = 0; // Value out of 400 which represents the value the QProgressBar widget should have.

    /**
     * @brief Helper method handling the creation of the world which the progress bar's simulation works in.
     */
    void setupProgressBarWorld();

public slots:
    /**
     * @brief Sets the new position the progress bar should stop at and starts the simulation letting the progress bar fall to its new position.
     * @param Percentage the progress bar should be set to.
     */
    void updateProgressBar(double newProgressPercentage);

    void checkAnswerButtonClicked();
    void toExplainButtonClicked();

private slots:
    /**
     * @brief Stimulate the progress bar world by a few steps.
     */
    void updateProgressBarWorld();

};

#endif // MAINWINDOW_H
