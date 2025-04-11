
//#include <_mingw_mac.h>
#include <model.h>
#include <bitset>


Model::Model()
{
    answer = 10011;
}

bool Model::checkBinaryAnswer(QString userInput)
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

QString Model::decimalToHex(int decimal) {
    return "0x" + QString::number(decimal, 16).toUpper();
}

QString Model::binaryToHex(int binary){
    // int to QString
    QString binaryString = QString::number(binary);

    // convert from binary string to decimal int
    bool isValid;
    int decimal = binaryString.toInt(&isValid, 2);  // base 2

    if (!isValid) {
        return "Not valid binary input!";
    }

    // return decimal to hex string adding the 0x prefix
    return "0x" + QString::number(decimal, 16).toUpper();
}

int Model::binaryToDecimal(int binary){
    QString binaryString = QString::number(binary);

    bool isValid;
    int decimal = binaryString.toInt(&isValid, 2);

    if (!isValid) {
        return -1;
    }

    return decimal;
}

int Model::hexToDecimal(QString hex) {
    bool isValid;

    if (hex.startsWith("0x") || hex.startsWith("0X")) {
        hex = hex.mid(2);
    }

    int decimal = hex.toInt(&isValid, 16);

    if (!isValid) {
        return -1;
    }

    return decimal;
}

int Model::hexToBinary(QString hex) {
    bool isValid;

    if (hex.startsWith("0x") || hex.startsWith("0X")) {
        hex = hex.mid(2);
    }

    int decimal = hex.toInt(&isValid, 16);
    if (!isValid) {
        return -1;
    }

    QString binaryString = QString::number(decimal, 2);
    return binaryString.toInt();
}

int Model::generateDecimalNumber()
{
    int decimalNumber = rand() % 256;
    answer = decimalNumber;
    return decimalNumber;
}

int Model::generateBinaryNumber()
{
    int binaryNumber = decimalToBinary(generateDecimalNumber());
    answer = binaryNumber;
    return binaryNumber;
}

QString Model::generateHexNumber()
{
    QString hexStringNumber = decimalToHex(generateDecimalNumber());
    int hexNumber = hexStringNumber.toInt();
    answer = hexNumber;
    return hexStringNumber;
}


