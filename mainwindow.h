#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <model.h>
#include "Box2D/Box2D.h"
#include <QTimer>
#include "modulenameenum.h"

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

    Module currentModule;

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

    void checkDecToBinaryAnswerButtonClicked();
    void checkDecToHexAnswerButtonClicked();
    void toExplainButtonClicked();
    /**
     * @brief Switches the shown page to the main menu.
     */
    void switchPageMainMenu();

    /**
     * @brief Switches the shown page to the decimal to binary explanation page.
     */
    void switchPageDBExplanation();

    /**
     * @brief Switches the shown page to the decimal to binary practice page.
     */
    void switchPageDBProblems();

    /**
     * @brief Switches the shown page to the binary to decimal explanation page.
     */
    void switchPageBDExplanation();

    /**
     * @brief Switches the shown page to the binary to decimal practice page.
     */
    void switchPageBDProblems();

    /**
     * @brief Switches the shown page to the decimal to hexadecimal explanation page.
     */
    void switchPageDHExplanation();

    /**
     * @brief Switches the shown page to the decimal to hexadecimal practice page.
     */
    void switchPageDHProblems();

    /**
     * @brief Switches the shown page to the hexadecimal to decimal explanation page.
     */
    void switchPageHDExplanation();

    /**
     * @brief Switches the shown page to the hexadecimal to decimal practice page.
     */
    void switchPageHDProblems();

    /**
     * @brief Switches the shown page to the binary to hexadecimal explanation page.
     */
    void switchPageBHExplanation();

    /**
     * @brief Switches the shown page to the binary to hexadecimal practice page.
     */
    void switchPageBHProblems();

    /**
     * @brief Switches the shown page to the hexadecimal to binary explanation page.
     */
    void switchPageHBExplanation();

    /**
     * @brief Switches the shown page to the hexadecimal to binary practice page.
     */
    void switchPageHBProblems();

    /**
     * @brief Goes back to the menu when the dec -> bin back to menu button is pressed.
     */
    void decToBinGoBackToMenu();

    /**
     * @brief Goes back to the menu when the dec -> hex back to menu button is pressed.
     */
    void decToHexGoBackToMenu();

private slots:
    /**
     * @brief Stimulate the progress bar world by a few steps.
     */
    void updateProgressBarWorld();

};

#endif // MAINWINDOW_H
