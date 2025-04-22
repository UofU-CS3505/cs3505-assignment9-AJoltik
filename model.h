/**
 * @file model.h
 * @author Drew Fenter, Jamison LaVanway, Matthew Mattamana, AJ Mees, Ethan Urowsky, Adam Wheeler
 * @date April 22, 2025
 */

#ifndef MODEL_H
#define MODEL_H

#include <QAudioOutput>
#include <QMediaPlayer>
#include <QObject>
#include <QWidget>
#include "modulenameenum.h"

/**
 * @brief The model class controls all of the core functionality of the conversion practice application.
 * Such as the logic for generating practice problems, checking user inputs, module completion, and audio feedback.
 */

class Model : public QWidget
{
    Q_OBJECT

private:
    int dbProblem;
    int dbProblemsSolved = 0;

    int bdProblem;
    int bdProblemsSolved = 0;

    int dhProblem;
    int dhProblemsSolved = 0;

    QString hdProblem;
    int hdProblemsSolved = 0;

    int bhProblem;
    int bhProblemsSolved = 0;

    QString hbProblem;
    int hbProblemsSolved = 0;

    QMediaPlayer *incorrectAnswerPlayer;
    QAudioOutput *incorrectAnswerOutput;

    QMediaPlayer *correctAnswerPlayer;
    QAudioOutput *correctAnswerOutput;

    bool switchAudio;

public slots:

    /**
     * @brief plays the audio when the player clicks the certificate button.
     */
    void playCompletedAudio();

    /**
     * @brief Generates the next problem for the given module.
     * @param Module to generate a problem for.
     */
    void nextProblem(Module currentModule);

    /**
     * @brief Retrieves the correct problem for the given page and signals the view to update the problem label with it.
     * @param Module being switched to.
     */
    void switchToPage(Module currentModule);

    /**
     * @brief Debug method which completes the current problem of the given module.
     * @param Module of the problem to solve.
     */
    void solveProblem(Module currentModule);

public:
    /**
     * @brief Default constructor for Model.
     */
    Model();

    /**
     * @brief Destructor for the model.
     */
    ~Model();

    /**
     * @brief Checks the given answer with the generated solution for the current module.
     * @param Users answer as a QString.
     * @param The module the user is currently practicing.
     * @return
     */
    bool checkAnswer(QString userInput, Module currentModule);

    /**
     * @brief Converts the given number to its binary form.
     * @param Number to convert from decimal form.
     * @return The number as binary.
     */
    int decimalToBinary(int decimal);

    /**
     * @brief Converts the given number to its hexadecimal form.
     * @param Number to convert from decimal form.
     * @return The number in hexadecimal representation.
     */
    QString decimalToHex(int decimal);

    /**
     * @brief Converts the given binary number to its hexadecimal form.
     * @param Number to convert from binary form.
     * @return The binary number in hexadecimal representation.
     */
    QString binaryToHex(int binary);

    /**
     * @brief Converts the given binary number to its decimal form.
     * @param Number to convert from binary form.
     * @return The binary number in decimal.
     */
    int binaryToDecimal(int binary);

    /**
     * @brief Converts the given hexadecimal number to decimal.
     * @param Number to convert from hexadecimal form.
     * @return The hexadecimal number in decimal.
     */
    int hexToDecimal(QString hex);

    /**
     * @brief Converts the given hexadecimal number to binary form.
     * @param Number to convert from hexadecimal form.
     * @return The hexadecimal number in binary.
     */
    int hexToBinary(QString hex);

    /**
     * @brief Generates a random decimal number between 0 - 255.
     * @return The generated number
     */
    int generateDecimalNumber();

    /**
     * @brief Generates a random binary number between 0000 0000
     * - 1111 1111
     * @return The generated number
     */
    int generateBinaryNumber();

    /**
     * @brief Generates a random hexadecimal number between 0x0 - 0xFF
     * @return The generated number
     */
    QString generateHexNumber();

    /**
     * @brief Generates a practice problem prompt based on the specified module.
     * @param String indicating the conversion type (e.g., "decToBin", "hexToDec", etc.).
     * @return String containing the practice problem prompt to display.
     */
    QString generateProblem(Module currentModule);

    /**
     * @brief Tells the view to update the progress bar depending on which module is currently displayed.
     * @param The module currently displayed.
     */
    void updateProgressBarFor(Module currentModule);

    /**
     * @brief plays the sound effects for when they get the question wrong.
     */
    void playIncorrectAudio();

    /**
     * @brief plays the sound effects for when they get the question right.
     */
    void playCorrectAudio();

    /**
     * @brief plays the sound effect for a completed module.
     */
    void playCompleteModuleAudio();

    /**
     * @brief checks to see if all modules are complete
     */
    bool checkAllModulesComplete();

private:
    /**
     * @brief checks user input if it is correct for a decimal number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkDecimalAnswer(QString userInput, int correctAnswer);

    /**
     * @brief checks user input if it is correct for a binary number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkBinaryAnswer(QString userInput, int correctAnswer);

    /**
     * @brief checks user input if it is correct for a hex number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkHexAnswer(QString userInput, QString correctAnswer);

signals:
    /**
     * @brief Sets the new position the progress bar should stop at and starts the simulation letting the progress bar fall to its new position.
     * @param Value out of the max the progress bar should be set to.
     * @param Maximum value the progress bar should represent.
     */
    void updateProgressBar(int value, int max);

    /**
     * @brief signal for when all modules are complete.
     */
    void allComplete();

    /**
     * @brief signal for when a user completes a module.
     */
    void moduleComplete(Module module);

    /**
     * @brief Tells the view to change the problem for the given module to the provided value.
     * @param Module whose label needs to change.
     * @param Problem to update the label with.
     */
    void updateProblemLabel(Module advancingModule, QString problem);
};

#endif // MODEL_H
