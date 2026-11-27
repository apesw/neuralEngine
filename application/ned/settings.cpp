#include "settings.h"
#include "ui_settings.h"

Settings::Settings(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Settings)
{
    ui->setupUi(this);
    setWindowTitle("Settings");

    connect(ui->closeButton, &QPushButton::clicked, this, &Settings::closeButtonClicked);
    connect(ui->saveButton, &QPushButton::clicked, this, &Settings::saveButtonClicked);
    connect(ui->modelsPathButton, &QPushButton::clicked, this, &Settings::onModelsPathBrowse);
    connect(ui->trainingPathButton, &QPushButton::clicked, this, &Settings::onTrainingPathBrowse);
    connect(ui->learningPathButton, &QPushButton::clicked, this, &Settings::onLearningPathBrowse);
    connect(ui->researchPathButton, &QPushButton::clicked, this, &Settings::onResearchPathBrowse);

}

Settings::~Settings()
{
    delete ui;
}

void Settings::closeButtonClicked()
{
    qDebug() << "on settings: close pressed";
    emit closeClicked();

}


void Settings::saveButtonClicked()
{
    qDebug() << "on settings: save clicked";
    emit saveClicked();
}

void Settings::onModelsPathBrowse()
{
    QString path = QFileDialog::getExistingDirectory(this, "Select Models Directory");
    if (!path.isEmpty()) {
        ui->modelsPathEdit->setText(path);
    }
}

void Settings::onTrainingPathBrowse()
{
    QString path = QFileDialog::getExistingDirectory(this, "Select Training Directory");
    if (!path.isEmpty()) {
        ui->trainingPathEdit->setText(path);
    }
}

void Settings::onLearningPathBrowse()
{
    QString path = QFileDialog::getExistingDirectory(this, "Select Learning Directory");
    if (!path.isEmpty()) {
        ui->learningPathEdit->setText(path);
    }
}

void Settings::onResearchPathBrowse()
{
    QString path = QFileDialog::getExistingDirectory(this, "Select Research Directory");
    if (!path.isEmpty()) {
        ui->researchPathEdit->setText(path);
    }
}
