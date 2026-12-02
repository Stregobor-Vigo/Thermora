
#include "ApplicationBootstrap.h"

#include <QApplication>

#include "../presentation/shell/MainWindow.h"
#include "../presentation/theme/ThemeManager.h"

int ApplicationBootstrap::run(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Thermora");
    app.setOrganizationName("Thermora");

    ThemeManager themeManager;
    themeManager.applySavedTheme();

    MainWindow window;
    window.show();

    return app.exec();
}
