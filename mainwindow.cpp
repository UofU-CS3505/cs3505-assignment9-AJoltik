#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), model(model),
    progressBarWorld(b2Vec2(0.0f, -10.0f)), progressBarWorldUpdateTimer() {
    ui->setupUi(this);
    ui->toMenuButton->setVisible(false);
    ui->pages->setCurrentWidget(ui->mainMenuPage);

    // Set progress bar to a certain style with no animation.
    ui->progressBar->setStyleSheet("QProgressBar{border: 2px solid grey; border-radius: 0px; text-align: center; } QProgressBar::chunk {background-color: #3add36; width: 1px;}");

    setupProgressBarWorld();

    connect(&progressBarWorldUpdateTimer, &QTimer::timeout, this, &MainWindow::updateProgressBarWorld);

    connect(ui->checkAnswersButton, &QPushButton::clicked, this, &MainWindow::checkAnswerButtonClicked);

    connect(ui->decToBinToPracticeButton, &QPushButton::clicked, this, [=]() {
        ui->pages->setCurrentWidget(ui->decToBinProblems);
    });

    connect(ui->decToBinToExplainButton, &QPushButton::clicked, this, [=]() {
        ui->pages->setCurrentWidget(ui->decToBinExplanationPage);
    });

    connect(ui->toMenuButton, &QPushButton::clicked, this, [=]() {
        ui->pages->setCurrentWidget(ui->mainMenuPage);
        ui->toMenuButton->setVisible(false);
        ui->toMenuButton->setEnabled(false);
        ui->checkAnswersButton->setEnabled(true);
        ui->decToBinToExplainButton->setEnabled(true);
        ui->feedbackLabel->setText("");
        ui->finalAnswerLine->setText("");
        ui->dbButton->setEnabled(false);
    });

    // Binary to Hex
    connect(ui->bhButton, &QPushButton::clicked, this, [=]() {
        ui->pages->setCurrentWidget(ui->binToHexPage);
    });

    // Binary to Decimal
    connect(ui->bdButton, &QPushButton::clicked, this, [=]() {
        ui->pages->setCurrentWidget(ui->binToDecPage);
    });
    connect(ui->toMenuButton, &QPushButton::clicked, this, &MainWindow::switchPageMainMenu);

    // Decimal to Binary
    connect(ui->dbButton, &QPushButton::clicked, this, &MainWindow::switchPageDBExplanation);
    connect(ui->decToBinToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageDBExplanation);
    connect(ui->decToBinToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageDBProblems);

    // Binary to Decimal
    connect(ui->bdButton, &QPushButton::clicked, this, &MainWindow::switchPageBDExplanation);
    // connect(ui->binToDecToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageBDExplanation);
    // connect(ui->binToDecToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageBDProblems);

    // Decimal to Hexadecimal
    connect(ui->dhButton, &QPushButton::clicked, this, &MainWindow::switchPageDHExplanation);
    // connect(ui->decToHexToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageDHExplanation);
    // connect(ui->decToHexToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageBHProblems);

    // Hexadecimal to Decimal
    connect(ui->hdButton, &QPushButton::clicked, this, &MainWindow::switchPageHDExplanation);
    // connect(ui->hexToDecToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageHDExplanation);
    // connect(ui->hexToDecToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageHDProblems);

    // Binary to Hexadecimal
    connect(ui->bhButton, &QPushButton::clicked, this, &MainWindow::switchPageBHExplanation);
    // connect(ui->binToHexToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageBHExplanation);
    // connect(ui->binToHexToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageBHProblems);

    // Hexadecimal to Binary
    connect(ui->hbButton, &QPushButton::clicked, this, &MainWindow::switchPageHBExplanation);
    // connect(ui->hexToBinToExplainButton, &QPushButton::clicked, this, &MainWindow::switchPageHBExplanation);
    // connect(ui->hexToBinToPracticeButton, &QPushButton::clicked, this, &MainWindow::switchPageHBProblems);


}

MainWindow::~MainWindow() { delete ui; }


void MainWindow::checkAnswerButtonClicked(){
    QString userAnswer = ui->finalAnswerLine->text();

    if(model->checkBinaryAnswer(userAnswer)) {
        ui->feedbackLabel->setText("Correct!");
        ui->checkAnswersButton->setEnabled(false);
        ui->decToBinToExplainButton->setEnabled(false);
        ui->toMenuButton->setVisible(true);
        ui->toMenuButton->setEnabled(true);
        updateProgressBar(0.16);
    }
    else {
        ui->feedbackLabel->setText("Not Quite!");
    }
}

void MainWindow::toExplainButtonClicked() {
    ui->pages->setCurrentWidget(ui->decToBinExplanationPage);

}

void MainWindow::updateProgressBar(double newProgressPercentage) {

    double oldProgressPercentage = ui->progressBar->value() / (double)ui->progressBar->maximum();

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
        progressBarBody->SetLinearVelocity(progressBarBody->GetLinearVelocity() + b2Vec2(0.0, -0.01));
    }

    b2BodyDef progressBarBarrierBodyDef;
    progressBarBarrierBodyDef.position.Set(0.0f, newBodyPosition);
    progressBarBarrierBody = progressBarWorld.CreateBody(&progressBarBarrierBodyDef);

    b2PolygonShape progressBarBarrierBox;
    progressBarBarrierBox.SetAsBox(50.0f, 0.0f);
    progressBarBarrierBody->CreateFixture(&progressBarBarrierBox, 0.0f);

    progressBarWorldUpdateTimer.start();
}

void MainWindow::updateProgressBarWorld() {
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
        ui->progressBar->setValue((int)(position.y * 100));
        progressBarWorldUpdateTimer.start();
    }
}

void MainWindow::setupProgressBarWorld() {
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

void MainWindow::switchPageMainMenu() {
    ui->pages->setCurrentWidget(ui->mainMenuPage);
}

// Decimal to Binary
void MainWindow::switchPageDBExplanation() {
    ui->pages->setCurrentWidget(ui->decToBinExplanationPage);
}

void MainWindow::switchPageDBProblems() {
    // ui->checkAnswersButton->setParent(ui->decToBinProblemsPage);
    // ui->toMainMenuButton->setParent(ui->decToBinProblemsPage);

    // ui->pages->setCurrentWidget(ui->decToBinProblemsPage);
}

// Binary to Decimal
void MainWindow::switchPageBDExplanation() {
    ui->pages->setCurrentWidget(ui->binToDecExplanationPage);
}

void MainWindow::switchPageBDProblems() {
    // ui->checkAnswersButton->setParent(ui->binToDecProblemsPage);
    // ui->toMainMenuButton->setParent(ui->binToDecProblemsPage);

    // ui->pages->setCurrentWidget(ui->binToDecProblemsPage);
}

// Decimal to Hexadecimal
void MainWindow::switchPageDHExplanation() {
    ui->pages->setCurrentWidget(ui->decToHexExplanationPage);
}

void MainWindow::switchPageDHProblems() {
    // ui->checkAnswersButton->setParent(ui->decToHexProblemsPage);
    // ui->toMainMenuButton->setParent(ui->decToHexProblemsPage);

    // ui->pages->setCurrentWidget(ui->decToHexProblemsPage);
}

// Hexadecimal to Decimal
void MainWindow::switchPageHDExplanation() {
    ui->pages->setCurrentWidget(ui->hexToDecExplanationPage);
}

void MainWindow::switchPageHDProblems() {
    // ui->checkAnswersButton->setParent(ui->hexToDecProblemsPage);
    // ui->toMainMenuButton->setParent(ui->hexToDecProblemsPage);

    // ui->pages->setCurrentWidget(ui->hexToDecProblemsPage);
}

// Binary to Hexadecimal
void MainWindow::switchPageBHExplanation() {
    ui->pages->setCurrentWidget(ui->binToHexExplanationPage);
}

void MainWindow::switchPageBHProblems() {
    // ui->checkAnswersButton->setParent(ui->binToHexProblemsPage);
    // ui->toMainMenuButton->setParent(ui->binToHexProblemsPage);

    // ui->pages->setCurrentWidget(ui->binToHexProblemsPage);
}

// Hexadecimal to Binary
void MainWindow::switchPageHBExplanation() {
    ui->pages->setCurrentWidget(ui->hexToBinExplanationPage);
}

void MainWindow::switchPageHBProblems() {
    // ui->checkAnswersButton->setParent(ui->hexToBinProblemsPage);
    // ui->toMainMenuButton->setParent(ui->hexToBinProblemsPage);

    // ui->pages->setCurrentWidget(ui->hexToBinProblemsPage);
}
