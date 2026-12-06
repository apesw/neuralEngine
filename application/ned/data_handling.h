#pragma once

#include <QString>
#include <string>

class data_handling {
  public:
    data_handling() {
        text_input = "";
        text_output = "";
        text_input_string = "";
        text_output_string = "";
    }

    ~data_handling() = default;

    void input_data(const QString input) {
        text_input = input;
        text_input_string = changeTo_String(input);
    }

    void input_std_data(const std::string input) {
        text_input = changeTo_QString(input);
        text_input_string = input;
    }

    QString get_input_data() {
        return text_input;
    }
    std::string get_input_std_data() {
        return text_input_string;
    }
    QString get_output_data() {
        return text_output;
    }
    std::string get_output_std_data() {
        return text_output_string;
    }

    QString changeTo_QString(const std::string input) {
        return QString::fromStdString(input);
    }

    std::string changeTo_String(const QString input) {
        return input.toStdString();
    }

    int index = 0;

  private:
    QString text_input;
    std::string text_input_string;
    QString text_output;
    std::string text_output_string;
};