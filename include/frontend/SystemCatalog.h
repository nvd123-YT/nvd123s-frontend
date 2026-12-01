#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

namespace frontend {

struct SystemInfo {
    QString id;
    QString name;
    QString manufacturer;
    QString generation;
    QStringList extensions;
};

class SystemCatalog final {
public:
    static const QVector<SystemInfo> &all();
    static const SystemInfo *byId(const QString &id);
    static QString detectSystemForFile(const QString &filePath);
};

} // namespace frontend
