#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "settings.h"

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

public slots:
    void settingsButtonClicked();

private:
    Ui::MainWindow *ui;

    Settings *settings;
};
#endif // MAINWINDOW_H
