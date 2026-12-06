#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>
#include <QFileDialog>
#include <QJsonObject>

#include "setup.h"

namespace Ui {
class Settings;
}

class Settings : public QDialog {
    Q_OBJECT

  public:
    explicit Settings(QWidget* parent = nullptr);
    ~Settings() override;

  signals:
    void closeClicked();
    void saveClicked(Setup& setThis);

  private slots:
    void closeButtonClicked();
    void saveButtonClicked();

  private:
    Ui::Settings* ui;
    Setup setup;
    void onModelsPathBrowse();
    void onTrainingPathBrowse();
    void onLearningPathBrowse();
    void onResearchPathBrowse();

    const QString settingsfile = "./settings.json";
};

#endif // SETTINGS_H
