#include "jsonparse.h"

#include <QTemporaryDir>
#include <gtest/gtest.h>

TEST(JsonParse, CreatesMissingChatLogAsEmptyArray) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    const QString path = directory.filePath("chat.json");
    QString error;

    ASSERT_TRUE(JsonParse::ensureJsonArrayFileExists(path, &error)) << error.toStdString();
    const QJsonDocument document = JsonParse::parseJsonArrayFile(path, &error);
    ASSERT_TRUE(document.isArray()) << error.toStdString();
    EXPECT_TRUE(document.array().isEmpty());
}

TEST(JsonParse, PreservesExistingChatLog) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    const QString path = directory.filePath("chat.json");
    const QByteArray contents = "[{\"message\":\"hello\"}]\n";
    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly));
    ASSERT_EQ(file.write(contents), contents.size());
    file.close();

    ASSERT_TRUE(JsonParse::ensureJsonArrayFileExists(path));
    ASSERT_TRUE(file.open(QIODevice::ReadOnly));
    EXPECT_EQ(file.readAll(), contents);
}

TEST(JsonParse, ReportsCreationAndParsingErrors) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    QString error;
    EXPECT_FALSE(JsonParse::ensureJsonArrayFileExists(directory.filePath("missing/chat.json"), &error));
    EXPECT_FALSE(error.isEmpty());

    const QString path = directory.filePath("chat.json");
    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly));
    ASSERT_EQ(file.write("{}"), 2);
    file.close();
    EXPECT_TRUE(JsonParse::parseJsonArrayFile(path, &error).isNull());
    EXPECT_EQ(error, QStringLiteral("Expected a JSON array"));
}
