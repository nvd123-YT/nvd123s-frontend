#include "frontend/MainWindow.h"

#include "frontend/SystemCatalog.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFont>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

namespace frontend {

namespace {
QString displaySystemName(const QString &systemId)
{
    if (const SystemInfo *system = SystemCatalog::byId(systemId)) {
        return system->name;
    }
    return systemId;
}

QString applicationStyle()
{
    return QStringLiteral(
        "QMainWindow, QDialog { background: #11151d; color: #edf1f7; }"
        "QWidget { color: #edf1f7; font-family: 'Segoe UI', 'Helvetica Neue', sans-serif; font-size: 13px; }"
        "QLabel#pageTitle { font-size: 25px; font-weight: 700; color: #ffffff; }"
        "QLabel#muted { color: #9aa7b8; }"
        "QListWidget, QTableWidget, QLineEdit { background: #1a202b; border: 1px solid #2b3544; border-radius: 8px; }"
        "QListWidget { padding: 7px; outline: 0; }"
        "QListWidget::item { padding: 9px 10px; border-radius: 6px; margin: 2px 0; }"
        "QListWidget::item:selected { background: #263b59; color: #ffffff; }"
        "QListWidget::item:hover { background: #222d3d; }"
        "QTableWidget { gridline-color: #2b3544; alternate-background-color: #1d2531; selection-background-color: #29466d; }"
        "QHeaderView::section { background: #202938; color: #aebbd0; border: 0; padding: 10px; font-weight: 600; }"
        "QLineEdit { padding: 9px 11px; }"
        "QPushButton { background: #26384f; border: 1px solid #3b506d; border-radius: 7px; padding: 9px 14px; }"
        "QPushButton:hover { background: #304867; }"
        "QPushButton:pressed { background: #1e2d41; }"
        "QPushButton#primary { background: #3878c9; border-color: #4a8bdd; font-weight: 600; }"
        "QPushButton#primary:hover { background: #4689dc; }"
        "QStatusBar { background: #0d1118; color: #9aa7b8; }"
        "QDialogButtonBox QPushButton { min-width: 90px; }"
    );
}
}

MainWindow::MainWindow(GameLibrary &library, EmulatorManager &emulators, QWidget *parent)
    : QMainWindow(parent)
    , m_library(library)
    , m_emulators(emulators)
{
    setWindowTitle(QStringLiteral("NVD Frontend"));
    resize(1280, 820);
    setMinimumSize(900, 600);
    setStyleSheet(applicationStyle());
    buildInterface();
    refreshGames();
}

void MainWindow::buildInterface()
{
    auto *root = new QWidget(this);
    auto *rootLayout = new QHBoxLayout(root);
    rootLayout->setContentsMargins(18, 18, 18, 18);
    rootLayout->setSpacing(16);

    auto *sidebar = new QWidget(root);
    sidebar->setFixedWidth(235);
    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(10);

    auto *brand = new QLabel(QStringLiteral("NVD FRONTEND"), sidebar);
    QFont brandFont = brand->font();
    brandFont.setBold(true);
    brandFont.setPointSize(14);
    brand->setFont(brandFont);

    auto *sidebarHint = new QLabel(QStringLiteral("YOUR GAME LIBRARY"), sidebar);
    sidebarHint->setObjectName(QStringLiteral("muted"));

    m_systemList = new QListWidget(sidebar);
    m_systemList->setSpacing(2);
    auto *allGames = new QListWidgetItem(QStringLiteral("All Games"));
    allGames->setData(Qt::UserRole, QString());
    m_systemList->addItem(allGames);

    for (const SystemInfo &system : SystemCatalog::all()) {
        auto *item = new QListWidgetItem(system.name);
        item->setData(Qt::UserRole, system.id);
        m_systemList->addItem(item);
    }
    m_systemList->setCurrentRow(0);

    auto *sidebarFooter = new QLabel(
        QStringLiteral("Desktop edition · v%1").arg(QApplication::applicationVersion()),
        sidebar
    );
    sidebarFooter->setObjectName(QStringLiteral("muted"));

    sidebarLayout->addWidget(brand);
    sidebarLayout->addSpacing(8);
    sidebarLayout->addWidget(sidebarHint);
    sidebarLayout->addWidget(m_systemList, 1);
    sidebarLayout->addWidget(sidebarFooter);

    auto *content = new QWidget(root);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(14);

    auto *header = new QHBoxLayout();
    auto *heading = new QVBoxLayout();
    auto *title = new QLabel(QStringLiteral("Your Library"), content);
    title->setObjectName(QStringLiteral("pageTitle"));
    auto *subtitle = new QLabel(QStringLiteral("Your games, organized in one place."), content);
    subtitle->setObjectName(QStringLiteral("muted"));
    heading->addWidget(title);
    heading->addWidget(subtitle);

    auto *headerButtons = new QHBoxLayout();
    auto *manageButton = new QPushButton(QStringLiteral("Manage Emulators"), content);
    auto *importButton = new QPushButton(QStringLiteral("＋  Import Folder"), content);
    importButton->setObjectName(QStringLiteral("primary"));
    headerButtons->addWidget(manageButton);
    headerButtons->addWidget(importButton);
    header->addLayout(heading, 1);
    header->addLayout(headerButtons);

    m_search = new QLineEdit(content);
    m_search->setPlaceholderText(QStringLiteral("Search your games…"));
    m_search->setClearButtonEnabled(true);

    m_librarySummary = new QLabel(content);
    m_librarySummary->setObjectName(QStringLiteral("muted"));

    m_gameTable = new QTableWidget(content);
    m_gameTable->setColumnCount(3);
    m_gameTable->setHorizontalHeaderLabels({
        QStringLiteral("GAME"),
        QStringLiteral("SYSTEM"),
        QStringLiteral("FILE LOCATION")
    });
    m_gameTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_gameTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_gameTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_gameTable->verticalHeader()->setVisible(false);
    m_gameTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_gameTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_gameTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_gameTable->setAlternatingRowColors(true);
    m_gameTable->setShowGrid(false);
    m_gameTable->setSortingEnabled(true);

    m_emptyState = new QLabel(
        QStringLiteral("Your library is empty.\n\nChoose Import Folder to scan your game collection."),
        content
    );
    m_emptyState->setAlignment(Qt::AlignCenter);
    m_emptyState->setObjectName(QStringLiteral("muted"));
    m_emptyState->setMinimumHeight(180);

    auto *launchButton = new QPushButton(QStringLiteral("Launch Selected Game"), content);
    launchButton->setObjectName(QStringLiteral("primary"));

    contentLayout->addLayout(header);
    contentLayout->addWidget(m_search);
    contentLayout->addWidget(m_librarySummary);
    contentLayout->addWidget(m_gameTable, 1);
    contentLayout->addWidget(m_emptyState);
    contentLayout->addWidget(launchButton, 0, Qt::AlignRight);

    rootLayout->addWidget(sidebar);
    rootLayout->addWidget(content, 1);
    setCentralWidget(root);

    connect(m_systemList, &QListWidget::currentItemChanged, this,
        [this](QListWidgetItem *current, QListWidgetItem *) {
            m_selectedSystem = current ? current->data(Qt::UserRole).toString() : QString();
            refreshGames();
        });
    connect(m_search, &QLineEdit::textChanged, this, [this]() { refreshGames(); });
    connect(importButton, &QPushButton::clicked, this, [this]() { importFolder(); });
    connect(manageButton, &QPushButton::clicked, this, [this]() { manageEmulators(); });
    connect(launchButton, &QPushButton::clicked, this, [this]() { launchSelected(); });
    connect(m_gameTable, &QTableWidget::cellDoubleClicked, this,
        [this](int, int) { launchSelected(); });
}

void MainWindow::refreshGames()
{
    QString error;
    const QVector<GameEntry> games = m_library.findGames(m_selectedSystem, m_search->text(), &error);
    if (!error.isEmpty()) {
        statusBar()->showMessage(error);
    }

    m_gameTable->setSortingEnabled(false);
    m_gameTable->setRowCount(static_cast<int>(games.size()));

    for (qsizetype row = 0; row < games.size(); ++row) {
        const GameEntry &game = games.at(row);
        auto *titleItem = new QTableWidgetItem(game.title);
        titleItem->setData(Qt::UserRole, game.path);
        titleItem->setData(Qt::UserRole + 1, game.systemId);
        m_gameTable->setItem(static_cast<int>(row), 0, titleItem);
        m_gameTable->setItem(static_cast<int>(row), 1, new QTableWidgetItem(displaySystemName(game.systemId)));
        m_gameTable->setItem(static_cast<int>(row), 2, new QTableWidgetItem(game.path));
    }
    m_gameTable->setSortingEnabled(true);

    const int total = m_library.gameCount();
    const QString scope = m_selectedSystem.isEmpty()
        ? QStringLiteral("All systems")
        : displaySystemName(m_selectedSystem);
    m_librarySummary->setText(
        QStringLiteral("%1 game(s) shown · %2 game(s) in library")
            .arg(static_cast<qlonglong>(games.size()))
            .arg(total)
    );
    m_emptyState->setVisible(games.isEmpty());
    m_gameTable->setVisible(!games.isEmpty());
    if (games.isEmpty()) {
        m_emptyState->setText(
            m_search->text().isEmpty()
                ? QStringLiteral("No games found for %1.\n\nChoose Import Folder to scan your game collection.")
                      .arg(scope)
                : QStringLiteral("No games match your search.")
        );
    }
}

void MainWindow::importFolder()
{
    const QString folder = QFileDialog::getExistingDirectory(
        this,
        QStringLiteral("Select a Game Folder"),
        QString(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );
    if (folder.isEmpty()) {
        return;
    }

    QString error;
    const int imported = m_library.scanDirectory(folder, &error);
    if (imported < 0) {
        QMessageBox::warning(this, QStringLiteral("Import Failed"), error);
        return;
    }

    refreshGames();
    statusBar()->showMessage(
        QStringLiteral("Imported %1 new game(s) from %2").arg(imported).arg(folder),
        8000
    );
}

void MainWindow::launchSelected()
{
    const int row = m_gameTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, QStringLiteral("Select a Game"), QStringLiteral("Choose a game from your library first."));
        return;
    }

    QTableWidgetItem *titleItem = m_gameTable->item(row, 0);
    if (!titleItem) {
        return;
    }

    GameEntry game;
    game.title = titleItem->text();
    game.path = titleItem->data(Qt::UserRole).toString();
    game.systemId = titleItem->data(Qt::UserRole + 1).toString();

    QString error;
    if (!m_emulators.launch(game, &error)) {
        QMessageBox::information(this, QStringLiteral("Cannot Launch Game"), error);
        return;
    }

    statusBar()->showMessage(QStringLiteral("Started %1").arg(game.title), 5000);
}

void MainWindow::manageEmulators()
{
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Manage Emulators"));
    dialog.setMinimumWidth(660);

    auto *layout = new QVBoxLayout(&dialog);
    auto *intro = new QLabel(
        QStringLiteral("Emulator engines are kept separate from the library. Bundled engines will be discovered in the application's emulators folder; you can also locate an existing executable."),
        &dialog
    );
    intro->setWordWrap(true);

    auto *list = new QListWidget(&dialog);
    auto *details = new QFormLayout();
    auto *path = new QLineEdit(&dialog);
    path->setPlaceholderText(QStringLiteral("Bundled or installed emulator executable"));
    auto *status = new QLabel(&dialog);
    status->setObjectName(QStringLiteral("muted"));
    auto *browse = new QPushButton(QStringLiteral("Locate…"), &dialog);
    auto *pathRow = new QHBoxLayout();
    pathRow->addWidget(path, 1);
    pathRow->addWidget(browse);
    auto *pathContainer = new QWidget(&dialog);
    pathContainer->setLayout(pathRow);
    details->addRow(QStringLiteral("Executable"), pathContainer);
    details->addRow(QStringLiteral("Status"), status);

    for (const EngineInfo &engine : m_emulators.engines()) {
        auto *item = new QListWidgetItem(engine.name);
        item->setData(Qt::UserRole, engine.id);
        list->addItem(item);
    }

    auto updateDetails = [this, list, path, status]() {
        const QListWidgetItem *item = list->currentItem();
        if (!item) {
            path->clear();
            status->clear();
            return;
        }
        const QString id = item->data(Qt::UserRole).toString();
        path->setText(m_emulators.configuredExecutable(id));
        for (const EngineInfo &engine : m_emulators.engines()) {
            if (engine.id == id) {
                status->setText(m_emulators.engineStatus(engine) + QStringLiteral(" — ") + engine.notes);
                break;
            }
        }
    };

    connect(list, &QListWidget::currentItemChanged, &dialog,
        [updateDetails](QListWidgetItem *, QListWidgetItem *) { updateDetails(); });
    connect(browse, &QPushButton::clicked, &dialog, [&dialog, path]() {
        const QString selected = QFileDialog::getOpenFileName(
            &dialog,
            QStringLiteral("Locate Emulator Executable"),
            path->text()
        );
        if (!selected.isEmpty()) {
            path->setText(selected);
        }
    });

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Close, &dialog);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, [&dialog, list, path, this]() {
        const QListWidgetItem *item = list->currentItem();
        if (item) {
            m_emulators.setConfiguredExecutable(item->data(Qt::UserRole).toString(), path->text().trimmed());
        }
        dialog.accept();
    });

    layout->addWidget(intro);
    layout->addWidget(list, 1);
    layout->addLayout(details);
    layout->addWidget(buttons);

    if (list->count() > 0) {
        list->setCurrentRow(0);
    }
    dialog.exec();
}

} // namespace frontend
