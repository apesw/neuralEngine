#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDialog>

namespace Ui {
    class Settings;
}

class Settings : public QDialog
{
    Q_OBJECT

public:
    explicit Settings(QWidget *parent = nullptr);
    ~Settings() override;

signals:
    void closeClicked();
    void saveClicked();

private slots:
    void closeButtonClicked();
    void saveButtonClicked();


private:
    Ui::Settings *ui;
};

#endif // SETTINGS_H
