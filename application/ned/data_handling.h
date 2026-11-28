#ifndef DATA_HANDLING_H
#define DATA_HANDLING_H

#include <QString>

class data_handling
{
public:
    data_handling();
    QString get_data();
    void input_data(QString);
    int index = 0;

private:
    QString text;
};

#endif // DATA_HANDLING_H
