#ifndef MODEL_H
#define MODEL_H

#include <QWidget>
#include "modulenameenum.h"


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

    int hdProblem;
    int hdProblemsSolved = 0;

    int bhProblem;
    int bhProblemsSolved = 0;

    int hbProblem;
    int hbProblemsSolved = 0;

    int decimalAnswer;
    int binaryAnswer;
    QString hexAnswer;
    double progress;

public:

    /**
     * @brief Default constructor for Model.
     */
    Model();

    /**
     * @brief checks user input if it is correct for a decimal number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkDecimalAnswer(QString userInput);

    /**
     * @brief checks user input if it is correct for a binary number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkBinaryAnswer(QString userInput);

    /**
     * @brief checks user input if it is correct for a hex number.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkHexAnswer(QString userInput);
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
    QString generatePracticePrompt(Module currentModule);

    /**
     * @brief Gets the current progress for the progress bar.
     * @return The progress.
     */
    double getProgress();
};

#endif // MODEL_H
