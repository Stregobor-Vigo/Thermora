#pragma once

#include <QMainWindow>
#include <QString>

#include "../theme/ThemeManager.h"

class QWidget;
class QPushButton;
class QResizeEvent;
class QGraphicsOpacityEffect;
class QPropertyAnimation;
class QStackedWidget;
class Sidebar;
class AppMenuBar;
class WelcomeScreen;
class ProjectsPage;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

signals:
    void openHomeRequested();
    void openProjectsRequested();
    void openModelSelectionRequested();
    void openResultsRequested();
    void openSettingsRequested();
    void aboutRequested();
    void projectOpenRequested(const QString &projectName);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateResponsiveLayout();
    void createThemeMenu();
    void animateThemeChange(ThemeManager::Theme theme);
    void startThemeFadeOut();

    Sidebar *sidebar_ = nullptr;
    AppMenuBar *appMenuBar_ = nullptr;
    QPushButton *menuButton_ = nullptr;

    QStackedWidget *pageStack_ = nullptr;
    WelcomeScreen *welcomeScreen_ = nullptr;
    ProjectsPage *projectsPage_ = nullptr;

    ThemeManager themeManager_;

    QGraphicsOpacityEffect *contentOpacityEffect_ = nullptr;
    QPropertyAnimation *themeAnimation_ = nullptr;

    ThemeManager::Theme pendingTheme_ = ThemeManager::Theme::Light;
    bool themeFadeOutPhase_ = true;
    bool sidebarCollapsed_ = false;
};
