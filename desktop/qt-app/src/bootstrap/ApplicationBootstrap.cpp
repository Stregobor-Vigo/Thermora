
#include "ApplicationBootstrap.h"

#include <QApplication>

#include "../presentation/shell/MainWindow.h"

int ApplicationBootstrap::run(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Thermora");
    app.setOrganizationName("Thermora");

    MainWindow window;
    window.show();

    return app.exec();
}
