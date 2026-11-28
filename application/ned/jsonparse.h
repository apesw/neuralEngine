#pragma once

#include <QString>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

class JsonParse
{
public:

    static QJsonObject parse(const QString &filePath) {
        QFile file(filePath);

        if (!file.open(QIODevice::ReadOnly)) {
            return {};
        }
        QJsonParseError error;

        QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);

        if (error.error != QJsonParseError::NoError || !document.isObject()) {
            return {};
        }

        return document.object();
    }

    static bool save(const QString &filePath, const QJsonObject &object) {
        QFile file(filePath);

        if (!file.open(
                QIODevice::WriteOnly |
                QIODevice::Truncate))
            return false;

        QJsonDocument document(object);

        file.write(
            document.toJson(QJsonDocument::Indented)
            );

        return true;
    }

    static QString getString(const QJsonObject &object, const QString &key) {
        return object.value(key).toString();
    }

    static bool getBool(const QJsonObject &object, const QString &key, bool defaultValue = false) {
        return object.contains(key)
        ? object.value(key).toBool()
        : defaultValue;
    }
};
