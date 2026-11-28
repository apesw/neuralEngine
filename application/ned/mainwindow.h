#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include "settings.h"
#include "jsonparse.h"
#include "data_handling.h"

// custom libraries
#include "core/orchestrator.hpp"
#include "core/computing.hpp"
#include "core/communication.hpp"
#include "core/paths.hpp"
#include "core/process_manager.hpp"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void SettingsCloseButtonClicked();
    void SettingsSaveButtonClicked();

    void mainWindowBrowseButtonAction();
    void readinputAction();

<<<<<<< HEAD
=======
    // orchestrator callback initialization
>>>>>>> 0df915f (Add orchestrator callback functionality to main window)
    void orchestratorInitialization();
    void orchestratorInitializationFailed(const std::string &error);
    void orchestratorResponse(const std::string &message);
    void orchestratorError(const std::string &error);

public slots:
    void settingsButtonClicked();

private:
    Ui::MainWindow *ui;

    Settings *settings;
    QString userInput;
    QString previousData;
    void fillOutput(QString data);
    Orchestrator orchestrator;

};
#endif // MAINWINDOW_H
