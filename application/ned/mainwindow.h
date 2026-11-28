#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include "settings.h"

// custom libraries
#include "core/orchestrator.hpp"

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
