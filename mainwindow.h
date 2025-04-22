/**
 * @file mainwindow.h
 * @author Drew Fenter, Jamison LaVanway, Matthew Mattamana, AJ Mees, Ethan Urowsky, Adam Wheeler
 * @date April 22, 2025
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "Box2D/Box2D.h"
#include "modulenameenum.h"
#include <model.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
* @brief This file defines the MainWindow class responsible for the main GUI interaction, page switching,
 * progress bar effects, and integration with the model for creating and checking module practice problems.
 */

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the main window.
     * @param Reference to the model class.
     * @param reference to the parent class.
     */
    MainWindow(Model *model, QWidget *parent = nullptr);

    /**
     * @brief Destructor for the main window.
     */
    ~MainWindow();

    /**
     * @brief brings up a file dialog where you can save the certificate.
     */
    void saveCertificateImage();

private:
    Ui::MainWindow *ui;
    Model *model;
    b2World progressBarWorld; // World where simulated falling for the progress bar is performed.
    b2Body *progressBarBody; // dynamic box whose y position from simulated falling is used as the progress bar value.
    b2Body *progressBarBarrierBody; // static box used as a barrier stopping the dynamic body at the right spot.
    QTimer progressBarWorldUpdateTimer;
    int currentProgressBarValue = 0; // Value out of 400 which represents the value the QProgressBar widget should have.

    Module currentModule;

    QTimer cpButtonFlashTimer;
    bool isRed = false;

    /**
     * @brief Helper method handling the creation of the world which the progress bar's simulation works in.
     */
    void setupProgressBarWorld();

    /**
     * @brief Finishes each of the modules so that the completion page shows up.
     */
    void finishModules();

public slots:
    /**
     * @brief Sets the new position the progress bar should stop at and starts the simulation letting the progress bar fall to its new position.
     * @param Value out of the max the progress bar should be set to.
     * @param Maximum value the progress bar should represent.
     */
    void updateProgressBar(int value, int max);

    /**
     * @brief Checks if the answer provided was correct for the current module.
     */
    void checkAnswerButtonClicked();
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
     * @brief Switches the shown page to the certificate page.
     */
    void switchPageCP();

    /**
     * @brief enables the certificate page.
     */
    void enableCP();

    /**
     * @brief styles the button green when a module is complete.
     */
    void moduleComplete(Module module);

private slots:
    /**
     * @brief Stimulate the progress bar world by a few steps.
     */
    void updateProgressBarWorld();

    /**
     * @brief Updates the label displaying the current problem for the current module with a new problem.
     * @param Module to update problem for.
     * @param The decimal/binary/hexadecimal being converted from.
     */
    void updateProblemLabel(Module advancingModule, QString problem);

signals:
    /**
     * @brief Tells the view to update the progress bar depending on which module is currently displayed.
     * @param The module currently displayed.
     */
    void updateProgressBarFor(Module currentModule);

    /**
     * @brief Tells the model to create a new problem for the current module.
     * @param The module currently displayed.
     */
    void nextProblem(Module currentModule);

    /**
     * @brief Tells the model to find the problem associated with the current module and and display it.
     * @param Current active module.
     */
    void switchToPage(Module currentModule);

    /**
     * @brief Tells the model to solve the current problem of the given module.
     * @param Module of the problem to solve.
     */
    void solveProblem(Module currentModule);
};

#endif // MAINWINDOW_H
