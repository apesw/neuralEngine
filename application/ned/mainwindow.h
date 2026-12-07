#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "data_handling.h"
#include "jsonparse.h"
#include "settings.h"
#include "setup.h"
#include <QFile>
#include <QFileDialog>
#include <QMainWindow>

// custom libraries
#include <neural_engine>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

  public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

  private slots:
    void SettingsCloseButtonClicked();
    void SettingsSaveButtonClicked(Setup& setThis);

    void mainWindowBrowseButtonAction();
    void readinputAction();

    // orchestrator callback initialization
    void orchestratorInitialization();
    void orchestratorInitializationFailed(const std::string& error);
    void orchestratorResponse(const std::string& message);
    void orchestratorError(const std::string& error);

  public slots:
    void settingsButtonClicked();

  private:
    Ui::MainWindow* ui;

    Settings* settings;
    QString userInput;
    QString previousData;
    data_handling dh;

    void fillOutput(QString data);
    Orchestrator orchestrator;

    Setup* setup = new Setup;
    JsonParse* chat = new JsonParse;
    const QString settingsfile = "./settings.json";
    const QString chatfile = "./chat.json";
};
#endif // MAINWINDOW_H
