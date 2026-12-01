#include "frontend/EmulatorManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QSettings>
#include <QStandardPaths>

namespace frontend {

namespace {
QString settingsKey(const QString &engineId)
{
    return QStringLiteral("engines/%1/executable").arg(engineId);
}
}

EmulatorManager::EmulatorManager()
{
    QFile manifest(QStringLiteral(":/resources/engines.json"));
    if (!manifest.open(QIODevice::ReadOnly)) {
        return;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(manifest.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        return;
    }

    const QJsonArray engineArray = document.object().value(QStringLiteral("engines")).toArray();
    for (const QJsonValue &value : engineArray) {
        if (!value.isObject()) {
            continue;
        }
        const QJsonObject object = value.toObject();
        EngineInfo engine;
        engine.id = object.value(QStringLiteral("id")).toString();
        engine.name = object.value(QStringLiteral("name")).toString();
        engine.executable = object.value(QStringLiteral("executable")).toString();
        engine.status = object.value(QStringLiteral("status")).toString(QStringLiteral("planned"));
        engine.license = object.value(QStringLiteral("license")).toString();
        engine.notes = object.value(QStringLiteral("notes")).toString();

        for (const QJsonValue &system : object.value(QStringLiteral("systems")).toArray()) {
            if (system.isString()) {
                engine.systems.push_back(system.toString());
            }
        }
        for (const QJsonValue &argument : object.value(QStringLiteral("arguments")).toArray()) {
            if (argument.isString()) {
                engine.arguments.push_back(argument.toString());
            }
        }

        if (!engine.id.isEmpty() && !engine.systems.isEmpty()) {
            m_engines.push_back(engine);
        }
    }
}

const QVector<EngineInfo> &EmulatorManager::engines() const
{
    return m_engines;
}

QString EmulatorManager::configuredExecutable(const QString &engineId) const
{
    QSettings settings;
    return settings.value(settingsKey(engineId)).toString();
}

void EmulatorManager::setConfiguredExecutable(const QString &engineId, const QString &path)
{
    QSettings settings;
    settings.setValue(settingsKey(engineId), path);
}

QString EmulatorManager::resolveExecutable(const EngineInfo &engine) const
{
    const QString configuredPath = configuredExecutable(engine.id);
    if (!configuredPath.isEmpty() && QFileInfo::exists(configuredPath)) {
        return configuredPath;
    }

    const QString applicationDirectory = QCoreApplication::applicationDirPath();
    const QStringList bundledCandidates = {
        QDir(applicationDirectory).filePath(QStringLiteral("emulators/%1/%2").arg(engine.id, engine.executable)),
        QDir(applicationDirectory).filePath(QStringLiteral("../Resources/emulators/%1/%2").arg(engine.id, engine.executable))
    };

    for (const QString &candidate : bundledCandidates) {
        if (QFileInfo::exists(candidate)) {
            return candidate;
        }
#ifdef Q_OS_WIN
        if (QFileInfo::exists(candidate + QStringLiteral(".exe"))) {
            return candidate + QStringLiteral(".exe");
        }
#endif
    }

    return QStandardPaths::findExecutable(engine.executable);
}

QString EmulatorManager::engineStatus(const EngineInfo &engine) const
{
    if (engine.status != QStringLiteral("ready")) {
        return QStringLiteral("Integration planned");
    }
    if (resolveExecutable(engine).isEmpty()) {
        return QStringLiteral("Not found");
    }
    return QStringLiteral("Available");
}

const EngineInfo *EmulatorManager::engineForSystem(const QString &systemId) const
{
    for (const EngineInfo &engine : m_engines) {
        if (engine.systems.contains(systemId)) {
            return &engine;
        }
    }
    return nullptr;
}

bool EmulatorManager::launch(const GameEntry &game, QString *error) const
{
    const EngineInfo *engine = engineForSystem(game.systemId);
    if (!engine) {
        if (error) {
            *error = QStringLiteral("No emulator integration is registered for this system yet.");
        }
        return false;
    }

    if (engine->status != QStringLiteral("ready")) {
        if (error) {
            *error = QStringLiteral("%1 is in the engine registry, but its integration is not ready yet.\n\n%2")
                         .arg(engine->name, engine->notes);
        }
        return false;
    }

    const QString executable = resolveExecutable(*engine);
    if (executable.isEmpty()) {
        if (error) {
            *error = QStringLiteral("%1 was not found. Use Manage Emulators to locate its executable, or place it in the bundled emulators folder.")
                         .arg(engine->name);
        }
        return false;
    }

    QStringList arguments;
    arguments.reserve(engine->arguments.size());
    for (const QString &argument : engine->arguments) {
        QString resolvedArgument = argument;
        resolvedArgument.replace(QStringLiteral("{game}"), game.path);
        arguments.push_back(resolvedArgument);
    }

    const QString workingDirectory = QFileInfo(game.path).absolutePath();
    if (!QProcess::startDetached(executable, arguments, workingDirectory)) {
        if (error) {
            *error = QStringLiteral("The emulator process could not be started:\n%1").arg(executable);
        }
        return false;
    }
    return true;
}

} // namespace frontend
