#pragma once

#include <QString>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QByteArray>
#include <iostream>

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

    static QJsonDocument parseJsonArrayFile(
        const QString& filePath,
        QString* errorMessage = nullptr)
        {
            QFile file(filePath);
            if (!file.open(QIODevice::ReadOnly)) {
                if (errorMessage)
                    *errorMessage = file.errorString();
                return {};
            }

            QJsonParseError parseError;
            const QJsonDocument document =
                QJsonDocument::fromJson(file.readAll(), &parseError);

            if (parseError.error != QJsonParseError::NoError ||
                !document.isArray()) {
                if (errorMessage)
                    *errorMessage = parseError.errorString();
                return {};
            }
            
            return document;
        }


    static bool save(const QString &filePath, const QJsonObject &object) {
        QFile file(filePath);

        if (!file.open(
                QIODevice::WriteOnly |
                QIODevice::Truncate))
            return false;

        QJsonDocument document(object);
        const QByteArray bytes = document.toJson(QJsonDocument::Indented);
        return file.write(bytes) == bytes.size();
    }

    static bool saveJsonArray(const QString &filePath, const QJsonArray &array) {
        QFile file(filePath);

        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return false;
        }
        const QByteArray bytes = QJsonDocument(array).toJson(QJsonDocument::Indented);
        return file.write(bytes) == bytes.size();
    }

    static QString getString(const QJsonObject &object, const QString &key) {
        return object.value(key).toString();
    }

    static bool getBool(const QJsonObject &object, const QString &key, bool defaultValue = false) {
        return object.contains(key)
        ? object.value(key).toBool()
        : defaultValue;
    }

    static QByteArray dumpJson(const QJsonObject &obj) {
        QByteArray json = QJsonDocument(obj).toJson(QJsonDocument::Compact);
        return json;
    }

    static QJsonObject qbyteToJsonObject(
                const QByteArray& bytes,
                QString* errorMessage = nullptr) 
    {
        QJsonParseError parseError;
        const QJsonDocument document = QJsonDocument::fromJson(bytes, &parseError);

        if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
            if (errorMessage)
                *errorMessage = parseError.errorString();
            return {};
        }

        return document.object();
    }
};
