
#include "MainWindowTest.h"

#include <QtTest/QtTest>
#include <QPushButton>
#include <QFrame>
#include <QtTest/QSignalSpy>

#include "../../src/presentation/shell/MainWindow.h"

void MainWindowTest::testWindowCreation()
{
    MainWindow window;

    QCOMPARE(window.windowTitle(), QString("Thermora Desktop"));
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

QTEST_MAIN(MainWindowTest)
