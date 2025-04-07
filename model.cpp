
#include <model.h>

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
