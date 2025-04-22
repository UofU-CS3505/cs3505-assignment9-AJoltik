//#include <_mingw_mac.h>
#include <bitset>
#include <model.h>

Model::Model() {
    incorrectAnswerPlayer = new QMediaPlayer;
    incorrectAnswerOutput = new QAudioOutput;
    incorrectAnswerOutput->setVolume(1.0);
    incorrectAnswerPlayer->setAudioOutput(incorrectAnswerOutput);

    correctAnswerPlayer = new QMediaPlayer;
    correctAnswerOutput = new QAudioOutput;
    correctAnswerOutput->setVolume(1.0);
    correctAnswerPlayer->setAudioOutput(correctAnswerOutput);

    // Generate initial problems for each module.
    generateProblem(DECTOBIN);
    generateProblem(BINTODEC);
    generateProblem(DECTOHEX);
    generateProblem(HEXTODEC);
    generateProblem(BINTOHEX);
    generateProblem(HEXTOBIN);
}

Model::~Model() {
    delete incorrectAnswerPlayer;
    delete incorrectAnswerOutput;

    delete correctAnswerPlayer;
    delete correctAnswerOutput;
}

bool Model::checkAnswer(QString userInput, Module currentModule) {
    switch (currentModule) {
    case BINTODEC:
        if (checkDecimalAnswer(userInput, binaryToDecimal(bdProblem))) {
            if (bdProblemsSolved < 3) {
                bdProblemsSolved++;
            }
            if (bdProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case DECTOBIN:
        if (checkBinaryAnswer(userInput, decimalToBinary(dbProblem))) {
            if (dbProblemsSolved < 3) {
                dbProblemsSolved++;
            }
            if (dbProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case DECTOHEX:
        if (checkHexAnswer(userInput, decimalToHex(dhProblem))) {
            if (dhProblemsSolved < 3) {
                dhProblemsSolved++;
            }
            if (dhProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case HEXTODEC:
        if (checkDecimalAnswer(userInput, hexToDecimal(hdProblem))) {
            if (hdProblemsSolved < 3) {
                hdProblemsSolved++;
            }
            if (hdProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case BINTOHEX:
        if (checkHexAnswer(userInput, binaryToHex(bhProblem))) {
            if (bhProblemsSolved < 3) {
                bhProblemsSolved++;
            }
            if (bhProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case HEXTOBIN:
        if (checkBinaryAnswer(userInput, hexToBinary(hbProblem))) {
            if (hbProblemsSolved < 3) {
                hbProblemsSolved++;
            }
            if (hbProblemsSolved == 3) {
                emit moduleComplete(currentModule);
                playCompleteModuleAudio();
            }
            else {
                playCorrectAudio();
            }
            checkAllModulesComplete();
            updateProgressBarFor(currentModule);
            return true;
        }
        playIncorrectAudio();
        return false;

    case NONE:
        return false;
    }
    return false;
}

void Model::playIncorrectAudio() {
    if (switchAudio) {
        switchAudio = false;
        incorrectAnswerPlayer->setSource(
            QUrl("qrc:/incorrectAudio/oh-brother-this-guy-stinks.mp3"));
        incorrectAnswerPlayer->play();
    } else {
        switchAudio = true;
        incorrectAnswerPlayer->setSource(QUrl("qrc:/incorrectAudio/y2mate_zqHtjzb.mp3"));
        incorrectAnswerPlayer->play();
    }
}

void Model::playCorrectAudio() {
    if (!switchAudio) {
        switchAudio = true;
        correctAnswerPlayer->setSource(QUrl("qrc:/correctAudio/good-job.mp3"));
        correctAnswerPlayer->play();
    } else {
        switchAudio = false;
        correctAnswerPlayer->setSource(
            QUrl("qrc:/correctAudio/i-like-what-you-got-good-job-r-m.mp3"));
        correctAnswerPlayer->play();
    }
}

bool Model::checkDecimalAnswer(QString userInput, int correctAnswer) {
    bool isInt;
    int userNumber = userInput.toInt(&isInt);
    if (!isInt) {
        return false;
    } else if (userNumber != correctAnswer) {
        return false;
    }
    return true;
}

bool Model::checkBinaryAnswer(QString userInput, int correctAnswer) {
    bool isInt;
    int userNumber = userInput.toInt(&isInt);
    if (!isInt) {
        return false;
    } else if (userNumber != correctAnswer) {
        return false;
    }
    return true;
}

bool Model::checkHexAnswer(QString userInput, QString correctAnswer) {
    if (userInput != correctAnswer) {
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

QString Model::binaryToHex(int binary) {
    // int to QString
    QString binaryString = QString::number(binary);

    // convert from binary string to decimal int
    bool isValid;
    int decimal = binaryString.toInt(&isValid, 2); // base 2

    if (!isValid) {
        return "Not valid binary input!";
    }

    // return decimal to hex string adding the 0x prefix
    return "0x" + QString::number(decimal, 16).toUpper();
}

int Model::binaryToDecimal(int binary) {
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

int Model::generateDecimalNumber() {
    int decimalNumber = rand() % 256;
    return decimalNumber;
}

int Model::generateBinaryNumber() {
    int binaryNumber = decimalToBinary(generateDecimalNumber());
    return binaryNumber;
}

QString Model::generateHexNumber() {
    QString hexStringNumber = decimalToHex(generateDecimalNumber());
    return hexStringNumber;
}

QString Model::generateProblem(Module currentModule) {
    switch (currentModule) {
    case DECTOBIN:
        dbProblem = generateDecimalNumber();
        return QString::number(dbProblem);
    case BINTODEC:
        bdProblem = generateBinaryNumber();
        return QString::number(bdProblem);
    case DECTOHEX:
        dhProblem = generateDecimalNumber();
        return QString::number(dhProblem);
    case HEXTODEC:
        hdProblem = generateHexNumber();
        return hdProblem;
    case BINTOHEX:
        bhProblem = generateBinaryNumber();
        return QString::number(bhProblem);
    case HEXTOBIN:
        hbProblem = generateHexNumber();
        return hbProblem;
    case NONE:
        return "Invalid module input.";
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

bool Model::checkAllModulesComplete() {
    bool decToBinComplete = (dbProblemsSolved == 3);
    bool binToDecComplete = (bdProblemsSolved == 3);
    bool decToHexComplete = (dhProblemsSolved == 3);
    bool hexToDecComplete = (hdProblemsSolved == 3);
    bool binToHexComplete = (bhProblemsSolved == 3);
    bool hexToBinComplete = (hbProblemsSolved == 3);
    bool allModulesComplete = decToBinComplete && binToDecComplete && decToHexComplete && hexToDecComplete && binToHexComplete && hexToBinComplete;

    if (allModulesComplete) {
        correctAnswerPlayer->setSource(
            QUrl("qrc:/correctAudio/"
                 "victory-mario-series-hq-super-smash-bros.mp3"));
        correctAnswerPlayer->play();
        emit allComplete();
        return true;
    }
    return false;
}

void Model::playCompletedAudio() {
    correctAnswerPlayer->setSource(
        QUrl("qrc:/correctAudio/"
             "congratulations-soldier-it-is-my-honor-to-bestow-upon-you-the-medal-of-heroes.mp3"));
    correctAnswerPlayer->play();
}

void Model::playCompleteModuleAudio() {
    correctAnswerPlayer->setSource(
        QUrl("qrc:/correctAudio/"
             "super-mario-bros_DhUAiGM.mp3"));
    correctAnswerPlayer->play();
}

void Model::nextProblem(Module currentModule) {
    QString newValue = generateProblem(currentModule);
    emit updateProblemLabel(currentModule, newValue);
}

void Model::switchToPage(Module currentModule) {
    switch (currentModule) {
    case DECTOBIN:
        emit updateProblemLabel(currentModule, QString::number(dbProblem));
        break;
    case BINTODEC:
        emit updateProblemLabel(currentModule, QString::number(bdProblem));
        break;
    case DECTOHEX:
        emit updateProblemLabel(currentModule, QString::number(dhProblem));
        break;
    case HEXTODEC:
        emit updateProblemLabel(currentModule, hdProblem);
        break;
    case BINTOHEX:
        emit updateProblemLabel(currentModule, QString::number(bhProblem));
        break;
    case HEXTOBIN:
        emit updateProblemLabel(currentModule, hbProblem);
        break;
    case NONE:
        break;
    }
}

void Model::solveProblem(Module currentModule) {
    switch (currentModule) {
    case DECTOBIN:
        if (bdProblemsSolved < 3) {
            bdProblemsSolved++;
        }
        if (bdProblemsSolved == 3) {
            emit moduleComplete(DECTOBIN);
        }
        updateProgressBarFor(NONE);
        break;
    case BINTODEC:
        if (dbProblemsSolved < 3) {
            dbProblemsSolved++;
        }
        if (dbProblemsSolved == 3) {
            emit moduleComplete(BINTODEC);
        }
        updateProgressBarFor(NONE);
        break;
    case DECTOHEX:
        if (dhProblemsSolved < 3) {
            dhProblemsSolved++;
        }
        if (dhProblemsSolved == 3) {
            emit moduleComplete(DECTOHEX);
        }
        updateProgressBarFor(NONE);
        break;
    case HEXTODEC:
        if (hdProblemsSolved < 3) {
            hdProblemsSolved++;
        }
        if (hdProblemsSolved == 3) {
            emit moduleComplete(HEXTODEC);
        }
        updateProgressBarFor(NONE);
        break;
    case BINTOHEX:
        if (bhProblemsSolved < 3) {
            bhProblemsSolved++;
        }
        if (bhProblemsSolved == 3) {
            emit moduleComplete(BINTOHEX);
        }
        updateProgressBarFor(NONE);
        break;
    case HEXTOBIN:
        if (hbProblemsSolved < 3) {
            hbProblemsSolved++;
        }
        if (hbProblemsSolved == 3) {
            emit moduleComplete(HEXTOBIN);
        }
        updateProgressBarFor(NONE);
        break;
    case NONE:
        break;
    }
}
