#include "ProjectsPageTest.h"

#include <QtTest/QtTest>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalSpy>

#include "../../src/presentation/screens/projects/ProjectsPage.h"
#include "../../src/presentation/widgets/cards/ProjectCard.h"

void ProjectsPageTest::pageCreation()
{
    ProjectsPage page;

    QCOMPARE(page.objectName(), QString("projectsPage"));
}

void ProjectsPageTest::pageHeaderDisplaysCorrectly()
{
    ProjectsPage page;

    auto *title = page.findChild<QLabel *>("projectsTitle");
    auto *subtitle = page.findChild<QLabel *>("projectsSubtitle");
    auto *sectionTitle = page.findChild<QLabel *>("projectsSectionTitle");

    QVERIFY(title);
    QVERIFY(subtitle);
    QVERIFY(sectionTitle);

    QCOMPARE(title->text(), QString("Мои проекты"));

    QCOMPARE(
        subtitle->text(),
        QString("Создавайте, открывайте и управляйте проектами Thermora")
    );

    QCOMPARE(sectionTitle->text(), QString("Недавние проекты"));
}

void ProjectsPageTest::searchFieldIsDisplayed()
{
    ProjectsPage page;

    auto *searchField =
        page.findChild<QLineEdit *>("projectsSearchField");

    QVERIFY(searchField);

    QCOMPARE(
        searchField->placeholderText(),
        QString("Поиск проектов...")
    );

    QVERIFY(searchField->isClearButtonEnabled());
}

void ProjectsPageTest::projectCardsAreDisplayed()
{
    ProjectsPage page;

    const auto cards = page.findChildren<ProjectCard *>();

    QCOMPARE(cards.size(), 2);

    QVERIFY(!cards.at(0)->isHidden());
    QVERIFY(!cards.at(1)->isHidden());
}

void ProjectsPageTest::projectCardDisplaysInformation()
{
    ProjectsPage page;

    const auto cards = page.findChildren<ProjectCard *>();

    QCOMPARE(cards.size(), 2);

    auto *firstTitle =
        cards.at(0)->findChild<QLabel *>("projectCardTitle");

    auto *firstDescription =
        cards.at(0)->findChild<QLabel *>("projectCardDescription");

    auto *firstDate =
        cards.at(0)->findChild<QLabel *>("projectCardDate");

    QVERIFY(firstTitle);
    QVERIFY(firstDescription);
    QVERIFY(firstDate);

    QCOMPARE(
        firstTitle->text(),
        QString("Система охлаждения корпуса")
    );

    QCOMPARE(
        firstDescription->text(),
        QString("Тепловое моделирование электронного корпуса")
    );

    QCOMPARE(
        firstDate->text(),
        QString("Изменён: 02.12.2026")
    );
}

void ProjectsPageTest::searchFiltersProjects()
{
    ProjectsPage page;

    auto *searchField =
        page.findChild<QLineEdit *>("projectsSearchField");

    const auto cards = page.findChildren<ProjectCard *>();

    QVERIFY(searchField);
    QCOMPARE(cards.size(), 2);

    searchField->setText("Система");

    QVERIFY(!cards.at(0)->isHidden());
    QVERIFY(cards.at(1)->isHidden());
}

void ProjectsPageTest::searchIsCaseInsensitive()
{
    ProjectsPage page;

    auto *searchField =
        page.findChild<QLineEdit *>("projectsSearchField");

    const auto cards = page.findChildren<ProjectCard *>();

    QVERIFY(searchField);

    searchField->setText("ТЕСТОВАЯ");

    QVERIFY(cards.at(0)->isHidden());
    QVERIFY(!cards.at(1)->isHidden());
}

void ProjectsPageTest::clearSearchRestoresProjects()
{
    ProjectsPage page;

    auto *searchField =
        page.findChild<QLineEdit *>("projectsSearchField");

    const auto cards = page.findChildren<ProjectCard *>();

    QVERIFY(searchField);

    searchField->setText("Система");

    QVERIFY(cards.at(1)->isHidden());

    searchField->clear();

    QVERIFY(!cards.at(0)->isHidden());
    QVERIFY(!cards.at(1)->isHidden());
}

void ProjectsPageTest::createProjectButtonEmitsSignal()
{
    ProjectsPage page;

    QSignalSpy spy(
        &page,
        &ProjectsPage::createProjectRequested
    );

    QVERIFY(spy.isValid());

    auto *button =
        page.findChild<QPushButton *>("createProjectButton");

    QVERIFY(button);

    button->click();

    QCOMPARE(spy.count(), 1);
}

void ProjectsPageTest::openProjectButtonEmitsSignal()
{
    ProjectsPage page;

    QSignalSpy spy(
        &page,
        &ProjectsPage::openProjectRequested
    );

    QVERIFY(spy.isValid());

    const auto cards = page.findChildren<ProjectCard *>();

    QCOMPARE(cards.size(), 2);

    auto *openButton =
        cards.at(0)->findChild<QPushButton *>("projectOpenButton");

    QVERIFY(openButton);

    openButton->click();

    QCOMPARE(spy.count(), 1);

    QCOMPARE(
        spy.takeFirst().at(0).toString(),
        QString("Система охлаждения корпуса")
    );
}

QTEST_MAIN(ProjectsPageTest)
