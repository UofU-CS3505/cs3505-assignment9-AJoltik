#ifndef MODEL_H
#define MODEL_H

#include <QWidget>


class Model : public QWidget
{
    Q_OBJECT

private:
    int answer;

public:

    /**
     * @brief Default constructor for Model.
     */
    Model();

    /**
     * @brief checks user input if it is correct.
     * @param userInput - the input from the user.
     * @return true if correct, false otherwise.
     */
    bool checkAnswer(QString userInput);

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
};

#endif // MODEL_H
