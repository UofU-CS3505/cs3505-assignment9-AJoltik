
#include <_mingw_mac.h>
#include <model.h>
#include <bitset>

Model::Model()
{

}

bool Model::checkAnswer(QString userInput)
{
    bool isInt;
    int userNumber = userInput.toInt(&isInt);
    if (!isInt)
    {
        return false;
    }
    else if (userNumber != answer)
    {
        return false;
    }
    return true;
}

int Model::decimalToBinary(int decimal) {
    QString decimalAsBinaryString = QString::fromStdString(std::bitset<8>(decimal).to_string());
    // Convert from QString back to int which is in binary.
    // No need to check validity, input string will always be a number.
    return decimalAsBinaryString.toInt(nullptr);
}
