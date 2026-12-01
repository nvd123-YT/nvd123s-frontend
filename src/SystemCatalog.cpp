#include "frontend/SystemCatalog.h"

#include <QFileInfo>

namespace frontend {

const QVector<SystemInfo> &SystemCatalog::all()
{
    static const QVector<SystemInfo> systems = {
        {QStringLiteral("atari2600"), QStringLiteral("Atari 2600"), QStringLiteral("Atari"), QStringLiteral("Home console"), {QStringLiteral("a26")}},
        {QStringLiteral("atari7800"), QStringLiteral("Atari 7800"), QStringLiteral("Atari"), QStringLiteral("Home console"), {QStringLiteral("a78")}},
        {QStringLiteral("lynx"), QStringLiteral("Atari Lynx"), QStringLiteral("Atari"), QStringLiteral("Handheld"), {QStringLiteral("lnx")}},
        {QStringLiteral("nes"), QStringLiteral("Nintendo Entertainment System"), QStringLiteral("Nintendo"), QStringLiteral("8-bit"), {QStringLiteral("nes"), QStringLiteral("unf"), QStringLiteral("unif")}},
        {QStringLiteral("fds"), QStringLiteral("Famicom Disk System"), QStringLiteral("Nintendo"), QStringLiteral("8-bit add-on"), {QStringLiteral("fds")}},
        {QStringLiteral("snes"), QStringLiteral("Super Nintendo"), QStringLiteral("Nintendo"), QStringLiteral("16-bit"), {QStringLiteral("sfc"), QStringLiteral("smc")}},
        {QStringLiteral("gb"), QStringLiteral("Game Boy"), QStringLiteral("Nintendo"), QStringLiteral("Handheld"), {QStringLiteral("gb")}},
        {QStringLiteral("gbc"), QStringLiteral("Game Boy Color"), QStringLiteral("Nintendo"), QStringLiteral("Handheld"), {QStringLiteral("gbc")}},
        {QStringLiteral("gba"), QStringLiteral("Game Boy Advance"), QStringLiteral("Nintendo"), QStringLiteral("Handheld"), {QStringLiteral("gba")}},
        {QStringLiteral("n64"), QStringLiteral("Nintendo 64"), QStringLiteral("Nintendo"), QStringLiteral("Home console"), {QStringLiteral("z64"), QStringLiteral("n64"), QStringLiteral("v64")}},
        {QStringLiteral("gamecube"), QStringLiteral("Nintendo GameCube"), QStringLiteral("Nintendo"), QStringLiteral("Home console"), {QStringLiteral("gcm"), QStringLiteral("rvz")}},
        {QStringLiteral("wii"), QStringLiteral("Nintendo Wii"), QStringLiteral("Nintendo"), QStringLiteral("Home console"), {QStringLiteral("wbfs"), QStringLiteral("wdf")}},
        {QStringLiteral("nds"), QStringLiteral("Nintendo DS"), QStringLiteral("Nintendo"), QStringLiteral("Handheld"), {QStringLiteral("nds"), QStringLiteral("dsi")}},
        {QStringLiteral("3ds"), QStringLiteral("Nintendo 3DS"), QStringLiteral("Nintendo"), QStringLiteral("Handheld"), {QStringLiteral("3ds"), QStringLiteral("cci"), QStringLiteral("cxi"), QStringLiteral("cia")}},
        {QStringLiteral("switch"), QStringLiteral("Nintendo Switch"), QStringLiteral("Nintendo"), QStringLiteral("Home console / handheld"), {QStringLiteral("nsp"), QStringLiteral("xci"), QStringLiteral("nsz"), QStringLiteral("xcz"), QStringLiteral("nro")}},
        {QStringLiteral("ps1"), QStringLiteral("PlayStation"), QStringLiteral("Sony"), QStringLiteral("Home console"), {}},
        {QStringLiteral("ps2"), QStringLiteral("PlayStation 2"), QStringLiteral("Sony"), QStringLiteral("Home console"), {}},
        {QStringLiteral("ps3"), QStringLiteral("PlayStation 3"), QStringLiteral("Sony"), QStringLiteral("Home console"), {QStringLiteral("pkg")}},
        {QStringLiteral("psp"), QStringLiteral("PlayStation Portable"), QStringLiteral("Sony"), QStringLiteral("Handheld"), {QStringLiteral("cso"), QStringLiteral("pbp")}},
        {QStringLiteral("saturn"), QStringLiteral("Sega Saturn"), QStringLiteral("Sega"), QStringLiteral("Home console"), {}},
        {QStringLiteral("dreamcast"), QStringLiteral("Sega Dreamcast"), QStringLiteral("Sega"), QStringLiteral("Home console"), {QStringLiteral("cdi"), QStringLiteral("gdi")}},
        {QStringLiteral("master-system"), QStringLiteral("Sega Master System"), QStringLiteral("Sega"), QStringLiteral("Home console"), {QStringLiteral("sms")}},
        {QStringLiteral("game-gear"), QStringLiteral("Sega Game Gear"), QStringLiteral("Sega"), QStringLiteral("Handheld"), {QStringLiteral("gg")}},
        {QStringLiteral("genesis"), QStringLiteral("Sega Genesis / Mega Drive"), QStringLiteral("Sega"), QStringLiteral("Home console"), {QStringLiteral("md"), QStringLiteral("gen")}},
        {QStringLiteral("sega32x"), QStringLiteral("Sega 32X"), QStringLiteral("Sega"), QStringLiteral("Add-on"), {QStringLiteral("32x")}},
        {QStringLiteral("neogeo"), QStringLiteral("Neo Geo"), QStringLiteral("SNK"), QStringLiteral("Arcade / home console"), {QStringLiteral("neo")}},
        {QStringLiteral("arcade"), QStringLiteral("Arcade"), QStringLiteral("Multiple"), QStringLiteral("Arcade"), {}}
    };
    return systems;
}

const SystemInfo *SystemCatalog::byId(const QString &id)
{
    for (const SystemInfo &system : all()) {
        if (system.id == id) {
            return &system;
        }
    }
    return nullptr;
}

QString SystemCatalog::detectSystemForFile(const QString &filePath)
{
    const QFileInfo info(filePath);
    const QString extension = info.suffix().toLower();
    const QString normalizedPath = info.absoluteFilePath().toLower();

    // Disc formats are ambiguous. Use folder names as hints rather than guessing.
    if (extension == QStringLiteral("iso")
        || extension == QStringLiteral("chd")
        || extension == QStringLiteral("cue")
        || extension == QStringLiteral("bin")) {
        if (normalizedPath.contains(QStringLiteral("ps2"))
            || normalizedPath.contains(QStringLiteral("playstation 2"))) {
            return QStringLiteral("ps2");
        }
        if (normalizedPath.contains(QStringLiteral("ps1"))
            || normalizedPath.contains(QStringLiteral("psx"))
            || normalizedPath.contains(QStringLiteral("playstation 1"))) {
            return QStringLiteral("ps1");
        }
        if (normalizedPath.contains(QStringLiteral("psp"))) {
            return QStringLiteral("psp");
        }
        if (normalizedPath.contains(QStringLiteral("saturn"))) {
            return QStringLiteral("saturn");
        }
        if (normalizedPath.contains(QStringLiteral("dreamcast"))) {
            return QStringLiteral("dreamcast");
        }
        if (normalizedPath.contains(QStringLiteral("gamecube"))
            || normalizedPath.contains(QStringLiteral("game cube"))) {
            return QStringLiteral("gamecube");
        }
        if (normalizedPath.contains(QStringLiteral("wii"))) {
            return QStringLiteral("wii");
        }
        return {};
    }

    for (const SystemInfo &system : all()) {
        if (system.extensions.contains(extension)) {
            return system.id;
        }
    }
    return {};
}

} // namespace frontend
