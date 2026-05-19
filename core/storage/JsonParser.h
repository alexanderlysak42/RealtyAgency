#pragma once

#include <QJsonArray>
#include <QString>

class JsonParser {
public:

    static QJsonArray readArray(const QString& path, QString* error = nullptr);

    static bool writeArraySafe(const QString& path, const QJsonArray& array, QString* error = nullptr);
};