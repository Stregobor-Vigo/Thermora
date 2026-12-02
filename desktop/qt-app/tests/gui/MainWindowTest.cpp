#include "MainWindowTest.h"

#include <QtTest/QtTest>
#include <QApplication>
#include <QPushButton>
#include <QFrame>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSettings>
#include <QGraphicsOpacityEffect>
#include <QWidget>
#include <QtTest/QSignalSpy>

#include "../../src/presentation/shell/MainWindow.h"
#include "../../src/presentation/theme/ThemeManager.h"

void MainWindowTest::initTestCase()
{
    QCoreApplication::setOrganizationName("ThermoraTests");
    QCoreApplication::setApplicationName("ThermoraDesktopTests");
}

void MainWindowTest::init()
{
    QSettings settings;
    settings.clear();
    settings.setValue("appearance/theme", "light");
    settings.sync();
}

void MainWindowTest::testWindowCreation()
{
    MainWindow window;

    QCOMPARE(window.windowTitle(), QString("Thermora"));
    QVERIFY(window.centralWidget());
}

void MainWindowTest::testWindowElements()
{
    MainWindow window;

    auto *sidebar = window.findChild<QFrame *>("sidebar");

    QVERIFY(sidebar);
    QVERIFY(window.findChild<QPushButton *>("menuButton"));

    QVERIFY(sidebar->findChild<QPushButton *>("homeButton"));
    QVERIFY(sidebar->findChild<QPushButton *>("projectsButton"));
    QVERIFY(sidebar->findChild<QPushButton *>("modelsButton"));
    QVERIFY(sidebar->findChild<QPushButton *>("settingsButton"));
}

void MainWindowTest::testSidebarInitialWidth()
{
    MainWindow window;

    window.resize(1200, 800);
    window.show();

    auto *sidebar = window.findChild<QFrame *>("sidebar");

    QVERIFY(sidebar);
    QTRY_COMPARE(sidebar->width(), 230);
}

void MainWindowTest::testSidebarManualCollapseAndExpand()
{
    MainWindow window;

    window.resize(1200, 800);
    window.show();

    auto *sidebar = window.findChild<QFrame *>("sidebar");
    auto *menuButton = window.findChild<QPushButton *>("menuButton");

    QVERIFY(sidebar);
    QVERIFY(menuButton);

    QTRY_COMPARE(sidebar->width(), 230);

    menuButton->click();
    QTRY_COMPARE(sidebar->width(), 80);

    menuButton->click();
    QTRY_COMPARE(sidebar->width(), 230);
}

void MainWindowTest::testSidebarResponsiveWidth()
{
    MainWindow window;

    window.show();

    auto *sidebar = window.findChild<QFrame *>("sidebar");

    QVERIFY(sidebar);

    window.resize(1099, 700);
    QTRY_COMPARE(sidebar->width(), 80);

    window.resize(1100, 700);
    QTRY_COMPARE(sidebar->width(), 230);

    window.resize(600, 700);
    QTRY_COMPARE(sidebar->width(), 80);
}

void MainWindowTest::testNavigationButtons()
{
    MainWindow window;

    auto *sidebar = window.findChild<QFrame *>("sidebar");

    QVERIFY(sidebar);

    auto *home = sidebar->findChild<QPushButton *>("homeButton");
    auto *projects = sidebar->findChild<QPushButton *>("projectsButton");
    auto *models = sidebar->findChild<QPushButton *>("modelsButton");
    auto *settings = sidebar->findChild<QPushButton *>("settingsButton");

    QVERIFY(home);
    QVERIFY(projects);
    QVERIFY(models);
    QVERIFY(settings);

    QVERIFY(home->isCheckable());
    QVERIFY(projects->isCheckable());
    QVERIFY(models->isCheckable());
    QVERIFY(settings->isCheckable());

    QVERIFY(home->isChecked());
    QVERIFY(!projects->isChecked());
    QVERIFY(!models->isChecked());
    QVERIFY(!settings->isChecked());
}

void MainWindowTest::testExclusiveNavigationSelection()
{
    MainWindow window;

    auto *sidebar = window.findChild<QFrame *>("sidebar");

    QVERIFY(sidebar);

    auto *home = sidebar->findChild<QPushButton *>("homeButton");
    auto *projects = sidebar->findChild<QPushButton *>("projectsButton");
    auto *models = sidebar->findChild<QPushButton *>("modelsButton");
    auto *settings = sidebar->findChild<QPushButton *>("settingsButton");

    QVERIFY(home);
    QVERIFY(projects);
    QVERIFY(models);
    QVERIFY(settings);

    projects->click();

    QVERIFY(projects->isChecked());
    QVERIFY(!home->isChecked());
    QVERIFY(!models->isChecked());
    QVERIFY(!settings->isChecked());

    settings->click();

    QVERIFY(settings->isChecked());
    QVERIFY(!home->isChecked());
    QVERIFY(!projects->isChecked());
    QVERIFY(!models->isChecked());
}

void MainWindowTest::testProjectsNavigationSignal()
{
    MainWindow window;

    QSignalSpy spy(&window, &MainWindow::openProjectsRequested);

    QVERIFY(spy.isValid());

    auto *sidebar = window.findChild<QFrame *>("sidebar");
    QVERIFY(sidebar);

    auto *button = sidebar->findChild<QPushButton *>("projectsButton");
    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void MainWindowTest::testModelSelectionNavigationSignal()
{
    MainWindow window;

    QSignalSpy spy(&window, &MainWindow::openModelSelectionRequested);

    QVERIFY(spy.isValid());

    auto *sidebar = window.findChild<QFrame *>("sidebar");
    QVERIFY(sidebar);

    auto *button = sidebar->findChild<QPushButton *>("modelsButton");
    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void MainWindowTest::testSettingsNavigationSignal()
{
    MainWindow window;

    QSignalSpy spy(&window, &MainWindow::openSettingsRequested);

    QVERIFY(spy.isValid());

    auto *sidebar = window.findChild<QFrame *>("sidebar");
    QVERIFY(sidebar);

    auto *button = sidebar->findChild<QPushButton *>("settingsButton");
    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void MainWindowTest::testTopMenuStructure()
{
    MainWindow window;

    QMenuBar *menuBar = window.menuBar();

    QVERIFY(menuBar);

    const QStringList expectedMenus = {
        "Thermora",
        "Файл",
        "Правка",
        "Вид",
        "Проект",
        "Моделирование",
        "Расчёт",
        "Окно",
        "Справка"
    };

    QCOMPARE(menuBar->actions().size(), expectedMenus.size());

    for (int i = 0; i < expectedMenus.size(); ++i) {
        QCOMPARE(menuBar->actions().at(i)->text(), expectedMenus.at(i));
        QVERIFY(menuBar->actions().at(i)->menu());
    }
}

void MainWindowTest::testTopMenuNavigationSignal()
{
    MainWindow window;

    QSignalSpy spy(&window, &MainWindow::openProjectsRequested);

    QVERIFY(spy.isValid());

    QMenuBar *menuBar = window.menuBar();
    QVERIFY(menuBar);

    QMenu *viewMenu = nullptr;

    for (QAction *action : menuBar->actions()) {
        if (action->text() == "Вид") {
            viewMenu = action->menu();
            break;
        }
    }

    QVERIFY(viewMenu);

    QAction *projectsAction = nullptr;

    for (QAction *action : viewMenu->actions()) {
        if (action->text() == "Мои проекты") {
            projectsAction = action;
            break;
        }
    }

    QVERIFY(projectsAction);

    projectsAction->trigger();

    QCOMPARE(spy.count(), 1);
}

void MainWindowTest::testNativeMenuBar()
{
    MainWindow window;

    QVERIFY(window.menuBar());

    QVERIFY(!window.menuBar()->actions().isEmpty());
}

void MainWindowTest::testThemeMenuActions()
{
    MainWindow window;

    QMenu *viewMenu = nullptr;

    for (QAction *action : window.menuBar()->actions()) {
        if (action->text() == "Вид") {
            viewMenu = action->menu();
            break;
        }
    }

    QVERIFY(viewMenu);

    QMenu *themeMenu = nullptr;

    for (QAction *action : viewMenu->actions()) {
        if (action->text() == "Тема") {
            themeMenu = action->menu();
            break;
        }
    }

    QVERIFY(themeMenu);

    QAction *lightAction = nullptr;
    QAction *darkAction = nullptr;

    for (QAction *action : themeMenu->actions()) {
        if (action->text() == "Светлая") {
            lightAction = action;
        }

        if (action->text() == "Тёмная") {
            darkAction = action;
        }
    }

    QVERIFY(lightAction);
    QVERIFY(darkAction);

    QVERIFY(lightAction->isCheckable());
    QVERIFY(darkAction->isCheckable());

    QVERIFY(lightAction->isChecked());
    QVERIFY(!darkAction->isChecked());

    darkAction->trigger();

    QVERIFY(darkAction->isChecked());
    QVERIFY(!lightAction->isChecked());
}

void MainWindowTest::testThemeManagerAppliesLightTheme()
{
    ThemeManager manager;

    manager.applySavedTheme();

    QCOMPARE(
        manager.currentTheme(),
        ThemeManager::Theme::Light
    );

    QVERIFY(!qApp->styleSheet().isEmpty());
}

void MainWindowTest::testThemeManagerAppliesDarkTheme()
{
    ThemeManager manager;

    manager.applySavedTheme();

    manager.setTheme(ThemeManager::Theme::Dark);

    QCOMPARE(
        manager.currentTheme(),
        ThemeManager::Theme::Dark
    );

    QVERIFY(!qApp->styleSheet().isEmpty());
}

void MainWindowTest::testThemeManagerSavesTheme()
{
    ThemeManager manager;

    manager.applySavedTheme();
    manager.setTheme(ThemeManager::Theme::Dark);

    QSettings settings;

    QCOMPARE(
        settings.value("appearance/theme").toString(),
        QString("dark")
    );
}

void MainWindowTest::testThemeManagerRestoresSavedTheme()
{
    {
        ThemeManager manager;

        manager.applySavedTheme();
        manager.setTheme(ThemeManager::Theme::Dark);
    }

    ThemeManager restoredManager;

    restoredManager.applySavedTheme();

    QCOMPARE(
        restoredManager.currentTheme(),
        ThemeManager::Theme::Dark
    );
}

void MainWindowTest::testThemeChangeAnimation()
{
    MainWindow window;

    window.show();

    QWidget *centralWidget = window.centralWidget();

    QVERIFY(centralWidget);

    auto *opacityEffect =
        qobject_cast<QGraphicsOpacityEffect *>(
            centralWidget->graphicsEffect()
        );

    QVERIFY(opacityEffect);

    QCOMPARE(opacityEffect->opacity(), 1.0);

    QMenu *viewMenu = nullptr;

    for (QAction *action : window.menuBar()->actions()) {
        if (action->text() == "Вид") {
            viewMenu = action->menu();
            break;
        }
    }

    QVERIFY(viewMenu);

    QMenu *themeMenu = nullptr;

    for (QAction *action : viewMenu->actions()) {
        if (action->text() == "Тема") {
            themeMenu = action->menu();
            break;
        }
    }

    QVERIFY(themeMenu);

    QAction *darkAction = nullptr;

    for (QAction *action : themeMenu->actions()) {
        if (action->text() == "Тёмная") {
            darkAction = action;
            break;
        }
    }

    QVERIFY(darkAction);

    const QString lightStyleSheet = qApp->styleSheet();

    darkAction->trigger();

    QTRY_VERIFY(opacityEffect->opacity() < 0.99);

    QTRY_VERIFY(qAbs(opacityEffect->opacity() - 1.0) < 0.01);

    QVERIFY(qApp->styleSheet() != lightStyleSheet);

    QSettings settings;

    QCOMPARE(
        settings.value("appearance/theme").toString(),
        QString("dark")
    );
}

QTEST_MAIN(MainWindowTest)