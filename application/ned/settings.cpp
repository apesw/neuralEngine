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

