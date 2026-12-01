#include "frontend/GameLibrary.h"

#include "frontend/SystemCatalog.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QUuid>

namespace frontend {

GameLibrary::GameLibrary(const QString &databasePath)
    : m_databasePath(databasePath)
    , m_connectionName(QStringLiteral("nvd_frontend_%1").arg(
          QUuid::createUuid().toString(QUuid::WithoutBraces)))
{
    if (m_databasePath.isEmpty()) {
        QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        if (appData.isEmpty()) {
            appData = QDir::homePath() + QStringLiteral("/.nvd-frontend");
        }
        m_databasePath = QDir(appData).filePath(QStringLiteral("library.sqlite3"));
    }
}

GameLibrary::~GameLibrary()
{
    if (m_database.isValid()) {
        m_database.close();
    }
    m_database = QSqlDatabase();
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool GameLibrary::initialize(QString *error)
{
    if (m_initialized) {
        return true;
    }

    const QFileInfo databaseInfo(m_databasePath);
    if (!QDir().mkpath(databaseInfo.absolutePath())) {
        if (error) {
            *error = QStringLiteral("Could not create the application data directory: %1")
                         .arg(databaseInfo.absolutePath());
        }
        return false;
    }

    m_database = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    m_database.setDatabaseName(m_databasePath);
    if (!m_database.open()) {
        if (error) {
            *error = m_database.lastError().text();
        }
        return false;
    }

    QSqlQuery query(m_database);
    const QStringList statements = {
        QStringLiteral("PRAGMA foreign_keys = ON"),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS games ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "title TEXT NOT NULL, "
            "system_id TEXT NOT NULL, "
            "path TEXT NOT NULL UNIQUE, "
            "added_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP)"
        ),
        QStringLiteral(
            "CREATE TABLE IF NOT EXISTS library_roots ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "path TEXT NOT NULL UNIQUE, "
            "added_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP)"
        ),
        QStringLiteral("CREATE INDEX IF NOT EXISTS idx_games_system ON games(system_id)"),
        QStringLiteral("CREATE INDEX IF NOT EXISTS idx_games_title ON games(title COLLATE NOCASE)")
    };

    for (const QString &statement : statements) {
        if (!query.exec(statement)) {
            if (error) {
                *error = query.lastError().text();
            }
            return false;
        }
    }

    m_initialized = true;
    return true;
}

bool GameLibrary::addRoot(const QString &directory, QString *error)
{
    if (!m_initialized && !initialize(error)) {
        return false;
    }

    const QFileInfo info(directory);
    if (!info.exists() || !info.isDir()) {
        if (error) {
            *error = QStringLiteral("The selected library folder does not exist.");
        }
        return false;
    }

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral("INSERT OR IGNORE INTO library_roots(path) VALUES(:path)"));
    query.bindValue(QStringLiteral(":path"), info.canonicalFilePath().isEmpty()
        ? info.absoluteFilePath() : info.canonicalFilePath());
    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return false;
    }
    return true;
}

int GameLibrary::scanDirectory(const QString &directory, QString *error)
{
    if (!m_initialized && !initialize(error)) {
        return -1;
    }

    const QFileInfo rootInfo(directory);
    if (!rootInfo.exists() || !rootInfo.isDir()) {
        if (error) {
            *error = QStringLiteral("The selected folder does not exist or is not a directory.");
        }
        return -1;
    }

    if (!addRoot(directory, error)) {
        return -1;
    }

    int imported = 0;
    QDirIterator iterator(
        rootInfo.absoluteFilePath(),
        QDir::Files | QDir::Readable | QDir::NoDotAndDotDot,
        QDirIterator::Subdirectories
    );

    while (iterator.hasNext()) {
        const QString filePath = iterator.next();
        const QString systemId = SystemCatalog::detectSystemForFile(filePath);
        if (systemId.isEmpty()) {
            continue;
        }

        const QFileInfo fileInfo(filePath);
        const QString canonicalPath = fileInfo.canonicalFilePath().isEmpty()
            ? fileInfo.absoluteFilePath() : fileInfo.canonicalFilePath();
        const QString title = fileInfo.completeBaseName().replace(QLatin1Char('_'), QLatin1Char(' '));

        QSqlQuery insert(m_database);
        insert.prepare(QStringLiteral(
            "INSERT OR IGNORE INTO games(title, system_id, path) "
            "VALUES(:title, :system_id, :path)"
        ));
        insert.bindValue(QStringLiteral(":title"), title);
        insert.bindValue(QStringLiteral(":system_id"), systemId);
        insert.bindValue(QStringLiteral(":path"), canonicalPath);

        if (!insert.exec()) {
            if (error) {
                *error = insert.lastError().text();
            }
            return -1;
        }
        if (insert.numRowsAffected() > 0) {
            ++imported;
        }
    }

    return imported;
}

QVector<GameEntry> GameLibrary::findGames(
    const QString &systemId,
    const QString &searchText,
    QString *error
) const
{
    QVector<GameEntry> games;
    if (!m_initialized) {
        if (error) {
            *error = QStringLiteral("The game library has not been initialized.");
        }
        return games;
    }

    QString statement = QStringLiteral("SELECT id, title, system_id, path FROM games WHERE 1 = 1");
    if (!systemId.isEmpty()) {
        statement += QStringLiteral(" AND system_id = :system_id");
    }
    if (!searchText.trimmed().isEmpty()) {
        statement += QStringLiteral(" AND title LIKE :search COLLATE NOCASE");
    }
    statement += QStringLiteral(" ORDER BY title COLLATE NOCASE ASC");

    QSqlQuery query(m_database);
    query.prepare(statement);
    if (!systemId.isEmpty()) {
        query.bindValue(QStringLiteral(":system_id"), systemId);
    }
    if (!searchText.trimmed().isEmpty()) {
        query.bindValue(QStringLiteral(":search"), QStringLiteral("%") + searchText.trimmed() + QStringLiteral("%"));
    }

    if (!query.exec()) {
        if (error) {
            *error = query.lastError().text();
        }
        return games;
    }

    while (query.next()) {
        GameEntry entry;
        entry.id = query.value(0).toInt();
        entry.title = query.value(1).toString();
        entry.systemId = query.value(2).toString();
        entry.path = query.value(3).toString();
        games.push_back(entry);
    }
    return games;
}

int GameLibrary::gameCount(QString *error) const
{
    if (!m_initialized) {
        if (error) {
            *error = QStringLiteral("The game library has not been initialized.");
        }
        return 0;
    }

    QSqlQuery query(m_database);
    if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM games")) || !query.next()) {
        if (error) {
            *error = query.lastError().text();
        }
        return 0;
    }
    return query.value(0).toInt();
}

} // namespace frontend
