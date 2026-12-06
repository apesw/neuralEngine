#include <string>

#include "mainwindow.h"
#include "settings.h"
#include "ui_mainwindow.h"

#include <QJsonDocument>
#include <QJsonObject>

// Adding libraries
// #include "parse/csvparse.hpp"
#include <utils>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow), settings(new Settings(this)) {
    settings->hide();
    ui->setupUi(this);
    setWindowTitle("Training & Learning System - v0.0.1");
    qDebug() << "MainWindow created";

    // settings connections
    connect(settings, &Settings::closeClicked, this, &MainWindow::SettingsCloseButtonClicked);
    connect(settings, &Settings::saveClicked, this, &MainWindow::SettingsSaveButtonClicked);
    connect(ui->settingsButton, &QPushButton::clicked, this, &MainWindow::settingsButtonClicked);

    // mainwindow connections
    connect(ui->mainWindowLearningPathButton, &QPushButton::clicked, this, &MainWindow::mainWindowBrowseButtonAction);

    connect(ui->sendTextButton, &QPushButton::clicked, this, &MainWindow::readinputAction);

    QJsonObject retValue = JsonParse::parse(settingsfile);
    setup->updateSettings(setup->data, retValue);

    qDebug() << "data: "
             << "\n"
             << setup->data.modelsDir << "\n"
             << setup->data.trainDir << "\n"
             << setup->data.learnDir << "\n"
             << setup->data.researchDir << "\n"
             << setup->data.model << "\n"
             << setup->data.batchSize << "\n"
             << setup->data.delay << "\n"
             << setup->data.initStartup;

    bool success = setup->saveSettings(settingsfile, setup->data);
    qDebug() << success;
    /*
     * ####################################################
     * Orchestrator Signal Handlers callbacks registration
     * ####################################################
     */

    orchestrator.setInitializedCallback([this]() { orchestratorInitialization(); });

    orchestrator.setInitializationFailedCallback(
        [this](const std::string& error) { orchestratorInitializationFailed(error); });

    orchestrator.setStatusMessageCallback([this](const std::string& message) { orchestratorResponse(message); });

    orchestrator.setErrorOccurredCallback([this](const std::string& error) { orchestratorError(error); });

    // orchestrator.initialise("./data/models/base"); // hardcoded test
    orchestrator.initialise(dh.changeTo_String(setup->data.modelsDir + "/base"));

    qDebug() << "Orchestrator is initialized: " << orchestrator.isInitialized();
}

MainWindow::~MainWindow() {
    if (settings) {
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
void MainWindow::SettingsSaveButtonClicked(Setup& setThis) {
    qDebug() << "Settings saved";

    // save settings (placeholder)
    qDebug() << "set this: "
             << "\n"
             << setThis.data.modelsDir;

    setup->data = setThis.data;
    setup->saveSettings(settingsfile, setup->data);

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
    if (!path.isEmpty()) {
        ui->mainWindowLearningPathInput->setText(path);
    }
}

void MainWindow::fillOutput(QString data) {
    ui->textOutput->setText(previousData + data);
}

void MainWindow::readinputAction() {
    previousData = ui->textOutput->toPlainText();
    userInput = ui->textInput->toPlainText();
    qDebug() << userInput + "\n";

    QString errorMessage;
    if (!chat->ensureJsonArrayFileExists(chatfile, &errorMessage)) {
        qWarning() << "Unable to create chat log" << chatfile << ":" << errorMessage;
        return;
    }

    QJsonDocument chatlog = chat->parseJsonArrayFile(chatfile, &errorMessage);
    if (chatlog.isNull()) {
        qWarning() << "Unable to read chat log" << chatfile << ":" << errorMessage;
        return;
    }
    qDebug() << chatlog.toJson();
    orchestrator.processRequest(dh.changeTo_String(userInput));

    ui->textInput->setText("");
    fillOutput("-----------------\n" + userInput + "\n--------------\n");
}

/*
 * ################################
 * Orchestrator function callbacks
 * ################################
 */
void MainWindow::orchestratorInitialization() {
    qDebug() << "orchestratorInitialization function.";
}
void MainWindow::orchestratorInitializationFailed(const std::string& error) {
    qDebug() << "orchestratorInitializationFailed function.";
    qDebug() << error;
}
void MainWindow::orchestratorResponse(const std::string& message) {
    qDebug() << "orchestratorResponse function.";
    ui->textOutput->setText(dh.changeTo_QString(message));
}
void MainWindow::orchestratorError(const std::string& error) {
    qDebug() << "orchestratorError function.";
    qDebug() << error;
}
