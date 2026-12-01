#include "frontend/SystemCatalog.h"

#include <QtTest>

class SystemCatalogTests final : public QObject {
    Q_OBJECT

private slots:
    void hasNintendoSwitch();
    void detectsSwitchCartridgesAndPackages();
    void detectsCommonRetroFormats();
    void doesNotGuessAmbiguousDiscImages();
};

void SystemCatalogTests::hasNintendoSwitch()
{
    const frontend::SystemInfo *switchSystem = frontend::SystemCatalog::byId(QStringLiteral("switch"));
    QVERIFY(switchSystem != nullptr);
    QCOMPARE(switchSystem->name, QStringLiteral("Nintendo Switch"));
}

void SystemCatalogTests::detectsSwitchCartridgesAndPackages()
{
    const QStringList paths = {
        QStringLiteral("/games/Switch/Game.nsp"),
        QStringLiteral("/games/Switch/Game.xci"),
        QStringLiteral("/games/Switch/Game.nsz"),
        QStringLiteral("/games/Switch/Game.xcz"),
        QStringLiteral("/games/Switch/Homebrew.nro")
    };

    for (const QString &path : paths) {
        QCOMPARE(frontend::SystemCatalog::detectSystemForFile(path), QStringLiteral("switch"));
    }
}

void SystemCatalogTests::detectsCommonRetroFormats()
{
    QCOMPARE(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/NES/Game.nes")), QStringLiteral("nes"));
    QCOMPARE(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/SNES/Game.sfc")), QStringLiteral("snes"));
    QCOMPARE(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/GBA/Game.gba")), QStringLiteral("gba"));
    QCOMPARE(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/N64/Game.z64")), QStringLiteral("n64"));
}

void SystemCatalogTests::doesNotGuessAmbiguousDiscImages()
{
    QVERIFY(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/Unknown/Game.iso")).isEmpty());
    QCOMPARE(frontend::SystemCatalog::detectSystemForFile(QStringLiteral("/games/PS2/Game.iso")), QStringLiteral("ps2"));
}

QTEST_GUILESS_MAIN(SystemCatalogTests)
#include "test_system_catalog.moc"
