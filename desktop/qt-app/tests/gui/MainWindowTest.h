
#pragma once

#include <QObject>

class MainWindowTest final : public QObject
{
    Q_OBJECT

private slots:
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
};
