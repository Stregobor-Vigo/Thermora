
#pragma once

#include <QObject>

class WelcomeScreenTest final : public QObject
{
    Q_OBJECT

private slots:
    void testScreenCreation();
    void testScreenElements();

    void testProjectsButton();
    void testNewProjectButton();
    void testSettingsButton();

    void testResponsiveLayoutDirection();
};
