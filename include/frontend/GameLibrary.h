#pragma once

#include <QSqlDatabase>
#include <QString>
#include <QVector>

namespace frontend {

struct GameEntry {
    int id = 0;
    QString title;
    QString systemId;
    QString path;
};

class GameLibrary final {
public:
    explicit GameLibrary(const QString &databasePath = QString());
    ~GameLibrary();

    GameLibrary(const GameLibrary &) = delete;
    GameLibrary &operator=(const GameLibrary &) = delete;

    bool initialize(QString *error = nullptr);
    int scanDirectory(const QString &directory, QString *error = nullptr);
    bool addRoot(const QString &directory, QString *error = nullptr);
    QVector<GameEntry> findGames(
        const QString &systemId = QString(),
        const QString &searchText = QString(),
        QString *error = nullptr
    ) const;
    int gameCount(QString *error = nullptr) const;

private:
    QString m_databasePath;
    QString m_connectionName;
    QSqlDatabase m_database;
    bool m_initialized = false;
};

} // namespace frontend
