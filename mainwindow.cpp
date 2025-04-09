#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(model)
    , world(b2Vec2(0.0f, -10.0f))
    , timer()
{
    ui->setupUi(this);

    // Set progress bar to a certain style with no animation.
    ui->progressBar->setStyleSheet("QProgressBar{border: 2px solid grey; border-radius: 0px; text-align: center; } QProgressBar::chunk {background-color: #3add36; width: 1px;}");

    // Define the min and max bodies.
    b2BodyDef minBodyDef;
    minBodyDef.position.Set(0.0f, -1.02f);

    // Call the body factory which allocates memory for the ground body
    // from a pool and creates the ground box shape (also from a pool).
    // The body is also added to the world.
    minBody = world.CreateBody(&minBodyDef);

    // Define the minimum and maximum box shapes.
    b2PolygonShape minBox;

    // The extents are the half-widths of the box.
    minBox.SetAsBox(50.0f, 0.0f);

    // Add the ground fixture to the ground body.
    minBody->CreateFixture(&minBox, 0.0f);

    // Define the dynamic body. We set its position and call the body factory.
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(0.0f, 0.0f);
    progressBarBody = world.CreateBody(&bodyDef);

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

    timer.setInterval(10);

    timer.start();

    connect(&timer, &QTimer::timeout, this, &MainWindow::updateWorld);

    connect(ui->valueSpinBox, &QSpinBox::valueChanged, this, &MainWindow::test);

    connect(ui->maxSpinBox, &QSpinBox::valueChanged, this, &MainWindow::test);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateProgressBar(int value, int max) {
    int oldProgressValue = ui->progressBar->value();
    int oldProgressMax = ui->progressBar->maximum();

    double oldProgressPercentage = oldProgressValue / (double)oldProgressMax;
    double newProgressPercentage = value / (double)max;

    if (oldProgressPercentage == newProgressPercentage) {
        // percentage is being set to the same thing, don't calculate anything.
        return;
    }

    timer.stop();
    // 6.04 is the distance between the max and min boxes max distance apart.
    // Subtract 1.02 so that a percentage of 0 means the min box is at the start.
    double newBodyPosition = newProgressPercentage * 5.04 - 1.02;

    if (minBody) {
        world.DestroyBody(minBody);
        minBody = nullptr;
    }

    b2BodyDef minBodyDef;
    minBodyDef.position.Set(0.0f, newBodyPosition);
    minBody = world.CreateBody(&minBodyDef);

    b2PolygonShape minBox;
    minBox.SetAsBox(50.0f, 0.0f);
    minBody->CreateFixture(&minBox, 0.0f);

    // if (maxBody) {
    //     world.DestroyBody(maxBody);
    //     maxBody = nullptr;
    // }

    if (oldProgressPercentage > newProgressPercentage) {
        // New percentage is less than current percentage, object should fall down.



        world.SetGravity(b2Vec2(0.0, -10.0));
        progressBarBody->SetLinearVelocity(b2Vec2(0.0, 0.01));
        qDebug() << "Moving Down";
    } else {
        // New percentage is greater than current percentage, object should fall up.

        // b2BodyDef maxBodyDef;
        // maxBodyDef.position.Set(0.0f, newBodyPosition);
        // maxBody = world.CreateBody(&maxBodyDef);

        // b2PolygonShape maxBox;
        // maxBox.SetAsBox(50.0f, 0.0f);
        // maxBody->CreateFixture(&maxBox, 0.0f);

        world.SetGravity(b2Vec2(0.0, 10.0));
        progressBarBody->SetLinearVelocity(b2Vec2(0.0, -0.01));
        qDebug() << "Moving Up";
    }

    timer.start();
}

void MainWindow::updateWorld() {
    // Prepare for simulation. Typically we use a time step of 1/60 of a
    // second (60Hz) and 10 iterations. This provides a high quality simulation
    // in most game scenarios.
    float32 timeStep = 1.0f / 60.0f;
    int32 velocityIterations = 6;
    int32 positionIterations = 2;
    // Instruct the world to perform a single step of simulation.
    // It is generally best to keep the time step and iterations fixed.
    world.Step(timeStep, velocityIterations, positionIterations);
    // Now print the position and angle of the body.
    b2Vec2 position = progressBarBody->GetPosition();

    ui->progressBar->setValue((int)(position.y * 100));
    ui->label->setText(QString::number(ui->progressBar->value()));
    timer.start();
}

void MainWindow::test() {
    int value = ui->valueSpinBox->value();
    int max = ui->maxSpinBox->value();
    updateProgressBar(value, max);
}
