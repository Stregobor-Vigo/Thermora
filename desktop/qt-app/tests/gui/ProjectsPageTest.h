#pragma once

#include <QObject>

class ProjectsPageTest final : public QObject
{
    Q_OBJECT

private slots:
    void pageCreation();
    void pageHeaderDisplaysCorrectly();
    void searchFieldIsDisplayed();
    void projectCardsAreDisplayed();
    void projectCardDisplaysInformation();
    void searchFiltersProjects();
    void searchIsCaseInsensitive();
    void clearSearchRestoresProjects();
    void createProjectButtonEmitsSignal();
    void openProjectButtonEmitsSignal();
};
