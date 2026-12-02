#pragma once

#include <QObject>

class ApplicationNavigationTest final : public QObject
{
    Q_OBJECT

private slots:
    void sidebarNavigationSwitchesPages();
    void welcomeScreenProjectsCardOpensProjects();
    void menuNavigationSwitchesPages();
    void newProjectActionsRequestModelSelection();
    void openingProjectEmitsSelectedProjectName();
    void projectSearchFiltersCards();
    void menuModelSelectionAndSettingsUpdateSidebar();
};