
#pragma once

#include <QObject>

class MainWindowTest final : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();

    void testWindowCreation();
    void testWindowElements();

    void testSidebarInitialWidth();
    void testSidebarManualCollapseAndExpand();
    void testSidebarResponsiveWidth();

    void testNavigationButtons();
    void testExclusiveNavigationSelection();

    void testProjectsNavigationSignal();
    void testModelSelectionNavigationSignal();
    void testSettingsNavigationSignal();

    void testTopMenuStructure();
    void testTopMenuNavigationSignal();
    void testNativeMenuBar();

    void testThemeMenuActions();
    void testThemeManagerAppliesLightTheme();
    void testThemeManagerAppliesDarkTheme();
    void testThemeManagerSavesTheme();
    void testThemeManagerRestoresSavedTheme();

    void testThemeChangeAnimation();
};
