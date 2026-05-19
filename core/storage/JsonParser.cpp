#include "core/storage/JsonParser.h"

#include <QFile>
#include <QSaveFile>
#include <QJsonDocument>
#include <QJsonParseError>

QJsonArray JsonParser::readArray(const QString& path, QString* error) {
    QFile file(path);

    if (!file.exists()) {
        return QJsonArray{};
    }

    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = "Не вдається відкрити файл для читання: " + path;
        }
        return QJsonArray{};
    }

    const QByteArray bytes = file.readAll();
    file.close();

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(bytes, &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        if (error) {
            *error = "Помилка парсингу JSON " + path + ": " + parseError.errorString();
        }
        return QJsonArray{};
    }

    if (!doc.isArray()) {
        if (error) {
            *error = "Кореневий елемент JSON не є масивом: " + path;
        }
        return QJsonArray{};
    }

    return doc.array();
}

// Create tmp file, write JSON, do commit (safe files replace)
bool JsonParser::writeArraySafe(const QString& path, const QJsonArray& array, QString* error) {

    QSaveFile file(path);

    if (!file.open(QIODevice::WriteOnly)) {
        if (error) {
            *error = "Не вдається відкрити файл для запису: " + path;
        }
        return false;
    }

    const QJsonDocument doc(array);

    if (const QByteArray bytes = doc.toJson(QJsonDocument::Indented); file.write(bytes) != bytes.size()) {
        if (error) {
            *error = "Не вдалося записати всі байти: " + path;
        }
        return false;
    }

    if (!file.commit()) {
        if (error) {
            *error = "Failed to commit file: " + path;
        }
        return false;
    }

    return true;
}