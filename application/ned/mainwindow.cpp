#include "mainwindow.h"
#include "settings.h"
#include "ui_mainwindow.h"

// Adding libraries
//#include ""

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , settings(new Settings(this))
{
    settings->hide();
    ui->setupUi(this);
    setWindowTitle("Training & Learning System - v0.0.1");
    qDebug() << "MainWindow created";

    connect(settings, &Settings::closeClicked, this, &MainWindow::SettingsCloseButtonClicked);
    connect(settings, &Settings::saveClicked, this, &MainWindow::SettingsSaveButtonClicked);
    connect(ui->settingsButton,&QPushButton::clicked, this, &MainWindow::settingsButtonClicked);
    connect(ui->mainWindowLearningPathButton, 
        &QPushButton::clicked, 
        this, 
        &MainWindow::mainWindowBrowseButtonAction
    );
    connect(ui->sendTextButton, &QPushButton::clicked,
    this, &MainWindow::readinputAction);

    qDebug() << "Orchestrator is initialized: " << orchestrator.isInitialized();
}

MainWindow::~MainWindow() {
    if(settings) {
        delete settings;
    }

    delete ui;
}



void MainWindow::SettingsCloseButtonClicked() {
    qDebug() << "Settings closed";
    settings->hide();
    settings->setEnabled(false);
    settings->close();

}
void MainWindow::SettingsSaveButtonClicked() {
    qDebug() << "Settings saved";

    // save settings (placeholder)

    // close settings after save
    settings->hide();
    settings->setEnabled(false);
    settings->close();

}


void MainWindow::settingsButtonClicked() {
    qDebug() << "Working?";
    if (!settings) {
        settings = new Settings(this);
    }
    // slots
    settings->show();
    settings->setEnabled(true);
    settings->raise();
    settings->activateWindow();
}

void MainWindow::mainWindowBrowseButtonAction() {
    qDebug() << "Browse clicked";
    QString path = QFileDialog::getExistingDirectory(this, "Select training data path");
    if(!path.isEmpty()) {
        ui->mainWindowLearningPathInput->setText(path);
    }
}

void MainWindow::fillOutput(QString data) {
    ui->textOutput->setText(previousData + data);
}

void MainWindow::readinputAction() {
    previousData = ui->textOutput->toPlainText();
    userInput = ui->textInput->toPlainText();
    qDebug() << userInput;
    ui->textInput->setText("");
    fillOutput("-----------------\n" + userInput + "\n--------------\n");

}