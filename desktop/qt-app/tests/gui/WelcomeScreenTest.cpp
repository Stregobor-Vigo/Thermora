
#include "WelcomeScreenTest.h"

#include <QtTest/QtTest>
#include <QLabel>
#include <QPushButton>
#include <QBoxLayout>
#include <QtTest/QSignalSpy>

#include "../../src/presentation/screens/welcome/WelcomeScreen.h"

void WelcomeScreenTest::testScreenCreation()
{
    WelcomeScreen screen;

    QCOMPARE(screen.objectName(), QString("welcomeScreen"));
}

void WelcomeScreenTest::testScreenElements()
{
    WelcomeScreen screen;

    auto *title = screen.findChild<QLabel *>("welcomeTitle");
    auto *subtitle = screen.findChild<QLabel *>("welcomeSubtitle");
    auto *projectsButton = screen.findChild<QPushButton *>("projectsButton");
    auto *newProjectButton = screen.findChild<QPushButton *>("newProjectButton");
    auto *settingsButton = screen.findChild<QPushButton *>("settingsButton");

    QVERIFY(title);
    QVERIFY(subtitle);
    QVERIFY(projectsButton);
    QVERIFY(newProjectButton);
    QVERIFY(settingsButton);

    QCOMPARE(title->text(), QString("THERMORA"));

    QCOMPARE(
        subtitle->text(),
        QString("Инженерная платформа теплового моделирования")
    );
}

void WelcomeScreenTest::testProjectsButton()
{
    WelcomeScreen screen;

    QSignalSpy spy(&screen, &WelcomeScreen::openProjects);

    QVERIFY(spy.isValid());

    auto *button = screen.findChild<QPushButton *>("projectsButton");

    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void WelcomeScreenTest::testNewProjectButton()
{
    WelcomeScreen screen;

    QSignalSpy spy(&screen, &WelcomeScreen::openModelSelection);

    QVERIFY(spy.isValid());

    auto *button = screen.findChild<QPushButton *>("newProjectButton");

    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void WelcomeScreenTest::testSettingsButton()
{
    WelcomeScreen screen;

    QSignalSpy spy(&screen, &WelcomeScreen::openSettings);

    QVERIFY(spy.isValid());

    auto *button = screen.findChild<QPushButton *>("settingsButton");

    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void WelcomeScreenTest::testResponsiveLayoutDirection()
{
    WelcomeScreen screen;

    auto *layout = screen.findChild<QBoxLayout *>("welcomeActionsLayout");

    QVERIFY(layout);

    screen.resize(900, 600);
    screen.show();

    QTRY_COMPARE(layout->direction(), QBoxLayout::LeftToRight);

    screen.resize(600, 600);

    QTRY_COMPARE(layout->direction(), QBoxLayout::TopToBottom);

    screen.resize(700, 600);

    QTRY_COMPARE(layout->direction(), QBoxLayout::LeftToRight);
}

QTEST_MAIN(WelcomeScreenTest)
