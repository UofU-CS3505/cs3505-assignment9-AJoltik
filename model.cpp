
//#include <_mingw_mac.h>
#include <model.h>
#include <bitset>


Model::Model()
{

}

bool Model::checkAnswer(QString userInput, Module currentModule) {
    switch (currentModule) {
    case BINTODEC:
        if (checkDecimalAnswer(userInput, binaryToDecimal(bdProblem))) {
            if (bdProblemsSolved < 3) {
                bdProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case DECTOBIN:
        if (checkBinaryAnswer(userInput, decimalToBinary(dbProblem))) {
            if (dbProblemsSolved < 3) {
                dbProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case DECTOHEX:
        if (checkHexAnswer(userInput, decimalToHex(dhProblem))) {
            if (dhProblemsSolved < 3) {
                dhProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case HEXTODEC:
        if (checkDecimalAnswer(userInput, hexToDecimal(hdProblem))) {
            if (hdProblemsSolved < 3) {
                hdProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case BINTOHEX:
        if (checkHexAnswer(userInput, binaryToHex(bhProblem))) {
            if (bhProblemsSolved < 3) {
                bhProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case HEXTOBIN:
        if (checkBinaryAnswer(userInput, hexToBinary(hbProblem))) {
            if (hbProblemsSolved < 3) {
                hbProblemsSolved++;
            }
            updateProgressBarFor(currentModule);
            return true;
        }
        return false;

    case NONE:
        return false;
    }
    return false;
}

bool Model::checkDecimalAnswer(QString userInput, int correctAnswer)
{
    bool isInt;
    int userNumber = userInput.toInt(&isInt);
    if (!isInt)
    {
        return false;
    }
    else if (userNumber != correctAnswer)
    {
        return false;
    }
    return true;
}

bool Model::checkBinaryAnswer(QString userInput, int correctAnswer)
{
    bool isInt;
    int userNumber = userInput.toInt(&isInt);
    if (!isInt)
    {
        return false;
    }
    else if (userNumber != correctAnswer)
    {
        return false;
    }
    return true;
}

bool Model::checkHexAnswer(QString userInput, QString correctAnswer)
{
    if (userInput != correctAnswer)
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
    return decimalNumber;
}

int Model::generateBinaryNumber()
{
    int binaryNumber = decimalToBinary(generateDecimalNumber());
    return binaryNumber;
}

QString Model::generateHexNumber()
{
    QString hexStringNumber = decimalToHex(generateDecimalNumber());
    return hexStringNumber;
}

QString Model::generatePracticePrompt(Module currentModule) {
    if (currentModule == Module::DECTOBIN) {
        dbProblem = generateDecimalNumber();
        return QString("What is %1 in binary?").arg(dbProblem);
    }
    else if (currentModule == Module::BINTODEC) {
        bdProblem = generateBinaryNumber();
        return QString("What is %1 in decimal?").arg(bdProblem);
    }
    else if (currentModule == Module::DECTOHEX) {
        dhProblem = generateDecimalNumber();
        return QString("What is %1 in hexadecimal?").arg(dhProblem);
    }
    else if (currentModule == Module::HEXTODEC) {
        hdProblem = generateHexNumber();
        return QString("What is %1 in decimal?").arg(hdProblem);
    }
    else if (currentModule == Module::BINTOHEX) {
        bhProblem = generateBinaryNumber();
        return QString("What is %1 in hexadecimal?").arg(bhProblem);
    }
    else if (currentModule == Module::HEXTOBIN) {
        hbProblem = generateHexNumber();
        return QString("What is %1 in binary?").arg(hbProblem);
    }

    return "Invalid module input.";
}

void Model::updateProgressBarFor(Module currentModule) {
    switch (currentModule) {
    case DECTOBIN:
        emit updateProgressBar(dbProblemsSolved, 3);
        break;
    case BINTODEC:
        emit updateProgressBar(bdProblemsSolved, 3);
        break;
    case DECTOHEX:
        emit updateProgressBar(dhProblemsSolved, 3);
        break;
    case HEXTODEC:
        emit updateProgressBar(hdProblemsSolved, 3);
        break;
    case BINTOHEX:
        emit updateProgressBar(bhProblemsSolved, 3);
        break;
    case HEXTOBIN:
        emit updateProgressBar(hbProblemsSolved, 3);
        break;
    case NONE:
        emit updateProgressBar(dbProblemsSolved + bdProblemsSolved + dhProblemsSolved + hdProblemsSolved + bhProblemsSolved + hbProblemsSolved, 18);
        break;
    }
}


