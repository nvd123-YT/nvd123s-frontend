#pragma once

#include "frontend/GameLibrary.h"

#include <QString>
#include <QStringList>
#include <QVector>

namespace frontend {

struct EngineInfo {
    QString id;
    QString name;
    QString executable;
    QStringList systems;
    QStringList arguments;
    QString status;
    QString license;
    QString notes;
};

class EmulatorManager final {
public:
    EmulatorManager();

    const QVector<EngineInfo> &engines() const;
    QString configuredExecutable(const QString &engineId) const;
    void setConfiguredExecutable(const QString &engineId, const QString &path);
    QString engineStatus(const EngineInfo &engine) const;
    bool launch(const GameEntry &game, QString *error = nullptr) const;

private:
    QString resolveExecutable(const EngineInfo &engine) const;
    const EngineInfo *engineForSystem(const QString &systemId) const;

    QVector<EngineInfo> m_engines;
};

} // namespace frontend
