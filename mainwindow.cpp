#include "mainwindow.h"
#include <QDate>
#include <QFileDialog>
#include <QPalette>
#include <QPixmap>
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(model)
    , progressBarWorld(b2Vec2(0.0f, -10.0f))
    , progressBarWorldUpdateTimer()
{
    ui->setupUi(this);
    ui->pages->setCurrentWidget(ui->mainMenuPage);

    originalX = ui->toMainMenuButton->x();
    originalY = ui->toMainMenuButton->y();

    ui->cpButton->setVisible(false);
    ui->cpButton->setDisabled(true);

    // Set progress bar to a certain style with no animation.
    ui->progressBar->setStyleSheet(
        "QProgressBar{border: 2px solid grey; border-radius: 0px; text-align: center; } "
        "QProgressBar::chunk {background-color: #3add36; width: 1px;}");

    styleMenuPage();
    setupProgressBarWorld();

    connect(&progressBarWorldUpdateTimer,
            &QTimer::timeout,
            this,
            &MainWindow::updateProgressBarWorld);

    connect(model, &Model::updateProgressBar, this, &MainWindow::updateProgressBar);

    connect(this, &MainWindow::updateProgressBarFor, model, &Model::updateProgressBarFor);

    connect(ui->checkAnswersButton,
            &QPushButton::clicked,
            this,
            &MainWindow::checkAnswerButtonClicked);

    connect(ui->toMainMenuButton, &QPushButton::clicked, this, &MainWindow::switchPageMainMenu);

    connect(this, &MainWindow::nextProblem, model, &Model::nextProblem);

    connect(this, &MainWindow::switchToPage, model, &Model::switchToPage);

    connect(model, &Model::updateProblemLabel, this, &MainWindow::updateProblemLabel);

    connect(model, &Model::moduleComplete, this, &MainWindow::moduleComplete);

    // Decimal to Binary
    connect(ui->dbButton, &QPushButton::clicked, this, &MainWindow::switchPageDBExplanation);
    connect(ui->decToBinToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageDBExplanation);
    connect(ui->decToBinToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageDBProblems);

    // Binary to Decimal
    connect(ui->bdButton, &QPushButton::clicked, this, &MainWindow::switchPageBDExplanation);
    connect(ui->binToDecToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageBDExplanation);
    connect(ui->binToDecToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageBDProblems);

    // Decimal to Hexadecimal
    connect(ui->dhButton, &QPushButton::clicked, this, &MainWindow::switchPageDHExplanation);
    connect(ui->decToHexToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageDHExplanation);
    connect(ui->decToHexToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageDHProblems);

    // Hexadecimal to Decimal
    connect(ui->hdButton, &QPushButton::clicked, this, &MainWindow::switchPageHDExplanation);
    connect(ui->hexToDecToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageHDExplanation);
    connect(ui->hexToDecToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageHDProblems);

    // Binary to Hexadecimal
    connect(ui->bhButton, &QPushButton::clicked, this, &MainWindow::switchPageBHExplanation);
    connect(ui->binToHexToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageBHExplanation);
    connect(ui->binToHexToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageBHProblems);

    // Hexadecimal to Binary
    connect(ui->hbButton, &QPushButton::clicked, this, &MainWindow::switchPageHBExplanation);
    connect(ui->hexToBinToExplainButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageHBExplanation);
    connect(ui->hexToBinToPracticeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::switchPageHBProblems);

    connect(ui->cpButton, &QPushButton::clicked, this, &MainWindow::switchPageCP);
    connect(ui->cpButton, &QPushButton::clicked, model, &Model::playCompletedAudio);

    connect(model, &Model::allComplete, this, &MainWindow::enableCP);
    connect(ui->saveButton, &QPushButton::clicked, this, &MainWindow::saveCertificateImage);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::checkAnswerButtonClicked()
{
    QString userAnswer = ui->finalAnswerLine->text();
    Module checkedModule = currentModule;

    if (model->checkAnswer(userAnswer, checkedModule)) {
        ui->feedbackLabel->setText("Correct!");
        ui->checkAnswersButton->setEnabled(false);

        QTimer::singleShot(2000, this, [this, checkedModule]() { emit nextProblem(checkedModule); });
        QTimer::singleShot(2000, this, [this]() { ui->checkAnswersButton->setEnabled(true); });
        QTimer::singleShot(2000, this, [this]() { ui->feedbackLabel->setText(""); });
        QTimer::singleShot(2000, this, [this]() { ui->finalAnswerLine->setText(""); });
    } else {
        ui->feedbackLabel->setText("Not Quite!");
    }
}

void MainWindow::updateProgressBar(int value, int max)
{
    double oldProgressPercentage = ui->progressBar->value() / (double) ui->progressBar->maximum();
    double newProgressPercentage = value / (double) max;

    currentProgressBarValue = newProgressPercentage * 400;

    if (oldProgressPercentage == newProgressPercentage) {
        // percentage is being set to the same thing, don't calculate anything.
        return;
    }

    progressBarWorldUpdateTimer.stop();

    progressBarWorld.DestroyBody(progressBarBarrierBody);

    // Body should travel between positions 0.0 and 4.0.
    double newBodyPosition = newProgressPercentage * 4.0;

    if (oldProgressPercentage > newProgressPercentage) {
        // New percentage is less than current percentage, object should fall down.
        progressBarWorld.SetGravity(b2Vec2(0.0, -10.0));
        // Offset the position because of the height of the static box.
        newBodyPosition -= 1.0;
        progressBarBody->SetLinearVelocity(progressBarBody->GetLinearVelocity() + b2Vec2(0.0, 0.01));

    } else {
        // New percentage is greater than current percentage, object should fall up.
        progressBarWorld.SetGravity(b2Vec2(0.0, 10.0));
        // Offset the position because of the height of the static box.
        newBodyPosition += 1.0;
        progressBarBody->SetLinearVelocity(progressBarBody->GetLinearVelocity()
                                           + b2Vec2(0.0, -0.01));
    }

    b2BodyDef progressBarBarrierBodyDef;
    progressBarBarrierBodyDef.position.Set(0.0f, newBodyPosition);
    progressBarBarrierBody = progressBarWorld.CreateBody(&progressBarBarrierBodyDef);

    b2PolygonShape progressBarBarrierBox;
    progressBarBarrierBox.SetAsBox(50.0f, 0.0f);
    progressBarBarrierBody->CreateFixture(&progressBarBarrierBox, 0.0f);

    progressBarWorldUpdateTimer.start();
}

void MainWindow::updateProgressBarWorld()
{
    float32 timeStep = 1.0f / 60.0f;
    int32 velocityIterations = 6;
    int32 positionIterations = 2;

    // Advance the world a few steps.
    progressBarWorld.Step(timeStep, velocityIterations, positionIterations);

    // Get the new position of the body.
    b2Vec2 position = progressBarBody->GetPosition();

    if (progressBarBody->GetLinearVelocity().y == 0) {
        ui->progressBar->setValue(currentProgressBarValue);
        progressBarWorldUpdateTimer.stop();
    } else {
        ui->progressBar->setValue((int) (position.y * 100));
        progressBarWorldUpdateTimer.start();
    }
}

void MainWindow::setupProgressBarWorld()
{
    // Define the min body.
    b2BodyDef progressBarBarrierBodyDef;
    progressBarBarrierBodyDef.position.Set(0.0f, -1.00f);
    progressBarBarrierBody = progressBarWorld.CreateBody(&progressBarBarrierBodyDef);

    // Define the minimum box shape.
    b2PolygonShape progressBarBarrierBox;
    progressBarBarrierBox.SetAsBox(50.0f, 0.0f);

    // Add the ground fixture to the ground body.
    progressBarBarrierBody->CreateFixture(&progressBarBarrierBox, 0.0f);

    // Define the dynamic body. We set its position and call the body factory.
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(0.0f, 0.0f);
    progressBarBody = progressBarWorld.CreateBody(&bodyDef);

    // Define another box shape for our dynamic body.
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox(1.0f, 1.0f);

    // Define the dynamic body fixture.
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;

    // Set the box density to be non-zero, so it will be dynamic.
    fixtureDef.density = 1.0f;

    // Override the default friction.
    fixtureDef.friction = 0.3f;

    fixtureDef.restitution = 0.5f;

    // Add the shape to the body.
    progressBarBody->CreateFixture(&fixtureDef);

    progressBarWorldUpdateTimer.setInterval(10);
}

void MainWindow::switchPageMainMenu()
{
    currentModule = NONE;
    ui->toMainMenuButton->move(originalX, originalY);
    ui->progressBar->setVisible(true);
    ui->feedbackLabel->setText("");
    ui->finalAnswerLine->setText("");
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->mainMenuPage);
}

// Decimal to Binary
void MainWindow::switchPageDBExplanation()
{
    currentModule = DECTOBIN;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->decToBinExplanationPage);
}

void MainWindow::switchPageDBProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->decToBinProblems);
    ui->finalAnswerLine->setParent(ui->decToBinProblems);
    ui->toMainMenuButton->setParent(ui->decToBinProblems);
    ui->practiceProblemLabel->setParent(ui->decToBinProblems);
    ui->feedbackLabel->setParent(ui->decToBinProblems);
    ui->finalAnswerLabel->setParent(ui->decToBinProblems);

    ui->pages->setCurrentWidget(ui->decToBinProblems);
}

// Binary to Decimal
void MainWindow::switchPageBDExplanation()
{
    currentModule = BINTODEC;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->binToDecExplanationPage);
}

void MainWindow::switchPageBDProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->binToDecProblems);
    ui->finalAnswerLine->setParent(ui->binToDecProblems);
    ui->toMainMenuButton->setParent(ui->binToDecProblems);
    ui->practiceProblemLabel->setParent(ui->binToDecProblems);
    ui->feedbackLabel->setParent(ui->binToDecProblems);
    ui->finalAnswerLabel->setParent(ui->binToDecProblems);

    ui->pages->setCurrentWidget(ui->binToDecProblems);
}

// Decimal to Hexadecimal
void MainWindow::switchPageDHExplanation()
{
    currentModule = DECTOHEX;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->decToHexExplanationPage);
}

void MainWindow::switchPageDHProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->decToHexProblems);
    ui->finalAnswerLine->setParent(ui->decToHexProblems);
    ui->toMainMenuButton->setParent(ui->decToHexProblems);
    ui->practiceProblemLabel->setParent(ui->decToHexProblems);
    ui->feedbackLabel->setParent(ui->decToHexProblems);
    ui->finalAnswerLabel->setParent(ui->decToHexProblems);

    ui->pages->setCurrentWidget(ui->decToHexProblems);
}

// Hexadecimal to Decimal
void MainWindow::switchPageHDExplanation()
{
    currentModule = HEXTODEC;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->hexToDecExplanationPage);
}

void MainWindow::switchPageHDProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->hexToDecProblems);
    ui->finalAnswerLine->setParent(ui->hexToDecProblems);
    ui->toMainMenuButton->setParent(ui->hexToDecProblems);
    ui->practiceProblemLabel->setParent(ui->hexToDecProblems);
    ui->feedbackLabel->setParent(ui->hexToDecProblems);
    ui->finalAnswerLabel->setParent(ui->hexToDecProblems);

    ui->pages->setCurrentWidget(ui->hexToDecProblems);
}

// Binary to Hexadecimal
void MainWindow::switchPageBHExplanation()
{
    currentModule = BINTOHEX;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->binToHexExplanationPage);
}

void MainWindow::switchPageBHProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->binToHexProblems);
    ui->finalAnswerLine->setParent(ui->binToHexProblems);
    ui->toMainMenuButton->setParent(ui->binToHexProblems);
    ui->practiceProblemLabel->setParent(ui->binToHexProblems);
    ui->feedbackLabel->setParent(ui->binToHexProblems);
    ui->finalAnswerLabel->setParent(ui->binToHexProblems);

    ui->pages->setCurrentWidget(ui->binToHexProblems);
}

// Hexadecimal to Binary
void MainWindow::switchPageHBExplanation()
{
    currentModule = HEXTOBIN;
    emit updateProgressBarFor(currentModule);

    ui->pages->setCurrentWidget(ui->hexToBinExplanationPage);
}

void MainWindow::switchPageHBProblems()
{
    emit switchToPage(currentModule);
    ui->checkAnswersButton->setParent(ui->hexToBinProblems);
    ui->finalAnswerLine->setParent(ui->hexToBinProblems);
    ui->toMainMenuButton->setParent(ui->hexToBinProblems);
    ui->practiceProblemLabel->setParent(ui->hexToBinProblems);
    ui->feedbackLabel->setParent(ui->hexToBinProblems);
    ui->finalAnswerLabel->setParent(ui->hexToBinProblems);

    ui->pages->setCurrentWidget(ui->hexToBinProblems);
}

void MainWindow::switchPageCP()
{
    ui->toMainMenuButton->setParent(ui->certificatePage);
    ui->toMainMenuButton->move(ui->toMainMenuButton->x(), ui->toMainMenuButton->y() + 120);
    ui->cpButton->setText("Certificate Page");
    cpButtonFlashTimer.stop();
    ui->cpButton->setStyleSheet("QPushButton {border: 2px solid black; border-radius: 10px; "
                                "padding: 5px; background-color: #F4A261;}"
                                "QPushButton::hover {background-color : #E9C46A;}");
    ui->pages->setCurrentWidget(ui->certificatePage);
    ui->progressBar->setVisible(false);
}

void MainWindow::styleMenuPage()
{
    QPalette pal = QPalette();

    pal.setColor(QPalette::Window, "#264653");

    ui->mainMenuPage->setAutoFillBackground(true);
    ui->mainMenuPage->setPalette(pal);

    ui->mainLabel->setStyleSheet("QLabel { border: 1px solid black; border-radius: 10px; padding: "
                                 "1px; background-color : #2A9D8F; }");
    ui->dbButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
    ui->dhButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
    ui->bdButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
    ui->bhButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
    ui->hdButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
    ui->hbButton->setStyleSheet("QPushButton {background-color : #E9C46A; border: 2px solid black; "
                                "border-radius: 10px; padding: 5px;}"
                                "QPushButton::hover {background-color : #F4A261;}");
}

void MainWindow::styleCertificatePage()
{
    QPalette pal = QPalette();

    pal.setColor(QPalette::Window, "#F0E68C");

    ui->certificatePage->setAutoFillBackground(true);
    ui->certificatePage->setPalette(pal);

    ui->certificatePage->setStyleSheet("QWidget { color: black; }");
    ui->certificateLabel->setStyleSheet("QLabel { color : #005B96; }");
    ui->presentLabel->setStyleSheet("QLabel {color : orange;} ");
    ui->nameLineEdit->setStyleSheet("QLineEdit {background-color : #F0E68C;}");
    ui->onLabel->setStyleSheet("QLabel {color : #097054;} ");
    ui->dateLabel->setText(QDate::currentDate().toString("MM-dd-yyyy"));
    ui->thanksLabel->setStyleSheet("QLabel {color : #005B96;} ");
    ui->reasonLabel->setStyleSheet("QLabel {color : #00A3E0;} ");
    ui->creatorsLabel->setStyleSheet("QLabel {color : #F6A600;} ");
    ui->saveButton->setStyleSheet("QPushButton {background-color : lightblue;}");
}

void MainWindow::enableCP()
{
    ui->cpButton->setVisible(true);
    ui->cpButton->setEnabled(true);
    styleCertificatePage();

    isRed = false;
    cpButtonFlashTimer.setInterval(300);
    connect(&cpButtonFlashTimer, &QTimer::timeout, this, [this]() {
        if (isRed) {
            ui->cpButton->setStyleSheet("QPushButton {background-color : white; border: 2px solid "
                                        "black; border-radius: 10px; padding: 5px;}"
                                        "QPushButton::hover {background-color : #E9C46A;}");
        } else {
            ui->cpButton->setStyleSheet("QPushButton {background-color : yellow; border: 2px solid "
                                        "black; border-radius: 10px; padding: 5px;}"
                                        "QPushButton::hover {background-color : #E9C46A;}");
        }
        isRed = !isRed;
    });
    cpButtonFlashTimer.start();
}

void MainWindow::saveCertificateImage()
{
    QString fileName = QFileDialog::getSaveFileName(nullptr,
                                                    "Save Certificate as Image",
                                                    "",
                                                    "PNG Image (*.png);;JPEG Image (*.jpg)");

    if (!fileName.isEmpty()) {
        ui->saveButton->setVisible(false);
        ui->toMainMenuButton->setVisible(false);
        QPixmap pixmap(ui->certificatePage->size());
        ui->certificatePage->render(&pixmap);
        pixmap.save(fileName);
    }
    ui->saveButton->setVisible(true);
    ui->toMainMenuButton->setVisible(true);
}

void MainWindow::updateProblemLabel(Module advancingModule, QString problem)
{
    QString prompt;
    switch (advancingModule) {
    case DECTOBIN:
        prompt = QString("What is %1 in binary?").arg(problem);
        break;
    case BINTODEC:
        prompt = QString("What is %1 in decimal?").arg(problem);
        break;
    case DECTOHEX:
        prompt = QString("What is %1 in hexadecimal?").arg(problem);
        break;
    case HEXTODEC:
        prompt = QString("What is %1 in decimal?").arg(problem);
        break;
    case BINTOHEX:
        prompt = QString("What is %1 in hexadecimal?").arg(problem);
        break;
    case HEXTOBIN:
        prompt = QString("What is %1 in binary?").arg(problem);
        break;
    case NONE:
        break;
    }

    ui->practiceProblemLabel->setText(prompt);
}

void MainWindow::moduleComplete(Module module)
{
    switch (module) {
    case DECTOBIN:
        ui->dbButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case BINTODEC:
        ui->bdButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case DECTOHEX:
        ui->dhButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case HEXTODEC:
        ui->hdButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case BINTOHEX:
        ui->bhButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case HEXTOBIN:
        ui->hbButton->setStyleSheet("QPushButton {background-color : green; border: 2px solid "
                                    "black; border-radius: 10px; padding: 5px;}"
                                    "QPushButton::hover {background-color : #06A6A0;}");
        break;
    case NONE:
        break;
    }
}
