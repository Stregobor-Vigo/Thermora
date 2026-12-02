#include <QtTest>
#include <QAbstractButton>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QSignalSpy>
#include <QStackedWidget>
#include <QLineEdit>

#include "../../src/presentation/shell/MainWindow.h"
#include "../../src/presentation/widgets/cards/ProjectCard.h"

class ApplicationNavigationTest final : public QObject
{
    Q_OBJECT

private:
    QAbstractButton *findButton(QWidget *parent, const char *name)
    {
        return parent->findChild<QAbstractButton *>(name);
    }

    QAction *findMenuAction(
        QMenuBar *bar,
        const QString &menuTitle,
        const QString &actionTitle
    )
    {
        for (QAction *menuAction : bar->actions()) {
            if (menuAction->text() != menuTitle || !menuAction->menu()) {
                continue;
            }

            for (QAction *action : menuAction->menu()->actions()) {
                if (action->text() == actionTitle) {
                    return action;
                }
            }
        }

        return nullptr;
    }

private slots:

    void sidebarNavigationSwitchesPages()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *stack =
            window.findChild<QStackedWidget *>("pageStack");

        auto *homeButton =
            findButton(&window, "homeButton");

        auto *projectsButton =
            findButton(&window, "projectsButton");

        QVERIFY(stack);
        QVERIFY(homeButton);
        QVERIFY(projectsButton);

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("welcomeScreen"));

        QTest::mouseClick(projectsButton, Qt::LeftButton);

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("projectsPage"));

        QVERIFY(projectsButton->isChecked());

        QTest::mouseClick(homeButton, Qt::LeftButton);

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("welcomeScreen"));

        QVERIFY(homeButton->isChecked());
    }

    void welcomeScreenProjectsCardOpensProjects()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *stack =
            window.findChild<QStackedWidget *>("pageStack");

        auto *projectsButton =
            findButton(&window, "projectsButton");

        QVERIFY(stack);

        auto *welcomeScreen =
            stack->findChild<QWidget *>("welcomeScreen");

        QVERIFY(welcomeScreen);

        auto *welcomeProjectsButton =
            findButton(welcomeScreen, "projectsButton");

        QVERIFY(welcomeProjectsButton);

        QTest::mouseClick(welcomeProjectsButton, Qt::LeftButton);

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("projectsPage"));

        QVERIFY(projectsButton);
        QVERIFY(projectsButton->isChecked());
    }

    void menuNavigationSwitchesPages()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *stack =
            window.findChild<QStackedWidget *>("pageStack");

        QVERIFY(stack);

        QAction *projectsAction = findMenuAction(
            window.menuBar(),
            "Вид",
            "Мои проекты"
        );

        QAction *homeAction = findMenuAction(
            window.menuBar(),
            "Вид",
            "Главная"
        );

        QVERIFY(projectsAction);
        QVERIFY(homeAction);

        projectsAction->trigger();

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("projectsPage"));

        homeAction->trigger();

        QCOMPARE(stack->currentWidget()->objectName(),
                 QString("welcomeScreen"));
    }

    void newProjectActionsRequestModelSelection()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        QSignalSpy spy(
            &window,
            &MainWindow::openModelSelectionRequested
        );

        QVERIFY(spy.isValid());

        auto *welcomeScreen =
            window.findChild<QWidget *>("welcomeScreen");

        QVERIFY(welcomeScreen);

        auto *welcomeNewProjectButton =
            findButton(welcomeScreen, "newProjectButton");

        QVERIFY(welcomeNewProjectButton);

        QTest::mouseClick(
            welcomeNewProjectButton,
            Qt::LeftButton
        );

        QCOMPARE(spy.count(), 1);

        auto *projectsButton =
            findButton(&window, "projectsButton");

        QVERIFY(projectsButton);

        QTest::mouseClick(projectsButton, Qt::LeftButton);

        auto *createProjectButton =
            findButton(&window, "createProjectButton");

        QVERIFY(createProjectButton);

        QTest::mouseClick(
            createProjectButton,
            Qt::LeftButton
        );

        QCOMPARE(spy.count(), 2);

        QAction *newProjectAction = findMenuAction(
            window.menuBar(),
            "Файл",
            "Новый проект"
        );

        QVERIFY(newProjectAction);

        newProjectAction->trigger();

        QCOMPARE(spy.count(), 3);
    }

    void openingProjectEmitsSelectedProjectName()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *projectsButton =
            findButton(&window, "projectsButton");

        QVERIFY(projectsButton);

        QTest::mouseClick(projectsButton, Qt::LeftButton);

        QSignalSpy spy(
            &window,
            &MainWindow::projectOpenRequested
        );

        QVERIFY(spy.isValid());

        auto cards =
            window.findChildren<ProjectCard *>("projectCard");

        QCOMPARE(cards.size(), 2);

        auto *openButton = findButton(
            cards.at(0),
            "projectOpenButton"
        );

        QVERIFY(openButton);

        QTest::mouseClick(openButton, Qt::LeftButton);

        QCOMPARE(spy.count(), 1);

        QCOMPARE(
            spy.takeFirst().at(0).toString(),
            QString("Система охлаждения корпуса")
        );
    }

    void projectSearchFiltersCards()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *projectsButton =
            findButton(&window, "projectsButton");

        QVERIFY(projectsButton);

        QTest::mouseClick(projectsButton, Qt::LeftButton);

        auto *searchField =
            window.findChild<QLineEdit *>("projectsSearchField");

        QVERIFY(searchField);

        auto cards =
            window.findChildren<ProjectCard *>("projectCard");

        QCOMPARE(cards.size(), 2);

        searchField->setText("Тестовая модель");

        QVERIFY(cards.at(0)->isHidden());
        QVERIFY(!cards.at(1)->isHidden());

        searchField->clear();

        QVERIFY(!cards.at(0)->isHidden());
        QVERIFY(!cards.at(1)->isHidden());
    }

    void menuModelSelectionAndSettingsUpdateSidebar()
    {
        MainWindow window;
        window.show();
        QCoreApplication::processEvents();

        auto *modelsButton =
            findButton(&window, "modelsButton");

        auto *settingsButton =
            findButton(&window, "settingsButton");

        QVERIFY(modelsButton);
        QVERIFY(settingsButton);

        QAction *modelsAction = findMenuAction(
            window.menuBar(),
            "Вид",
            "Выбор модели"
        );

        QAction *settingsAction = findMenuAction(
            window.menuBar(),
            "Вид",
            "Настройки"
        );

        QVERIFY(modelsAction);
        QVERIFY(settingsAction);

        modelsAction->trigger();
        QVERIFY(modelsButton->isChecked());

        settingsAction->trigger();
        QVERIFY(settingsButton->isChecked());
    }
};

QTEST_MAIN(ApplicationNavigationTest)

#include "ApplicationNavigationTest.moc"
