#include "frontend/EmulatorManager.h"
#include "frontend/GameLibrary.h"
#include "frontend/MainWindow.h"

#include <QApplication>
#include <QMessageBox>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("NVD Frontend"));
    QApplication::setApplicationVersion(QStringLiteral(NVD_FRONTEND_VERSION));
    QApplication::setOrganizationName(QStringLiteral("NVD"));

    if (QStyle *style = QStyleFactory::create(QStringLiteral("Fusion"))) {
        QApplication::setStyle(style);
    }

    frontend::GameLibrary library;
    QString error;
    if (!library.initialize(&error)) {
        QMessageBox::critical(
            nullptr,
            QStringLiteral("NVD Frontend — Database Error"),
            QStringLiteral("The game library could not be opened:\n%1").arg(error)
        );
        return 1;
    }

    frontend::EmulatorManager emulators;
    frontend::MainWindow window(library, emulators);
    window.show();

    return app.exec();
}
