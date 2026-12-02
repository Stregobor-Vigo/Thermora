
#include "MainWindow.h"

#include "../screens/welcome/WelcomeScreen.h"
#include "../screens/projects/ProjectsPage.h"
#include "../widgets/sidebar/Sidebar.h"
#include "../widgets/menu/AppMenuBar.h"

#include <QAction>
#include <QActionGroup>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QResizeEvent>
#include <QMenu>
#include <QScrollArea>
#include <QStackedWidget>
#include <QFrame>
#include <QAbstractAnimation>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Thermora");
    resize(1200, 800);
    setMinimumSize(420, 560);

    themeManager_.applySavedTheme();
    pendingTheme_ = themeManager_.currentTheme();

    appMenuBar_ = new AppMenuBar(this);
    appMenuBar_->setNativeMenuBar(true);
    setMenuBar(appMenuBar_);

    createThemeMenu();

    auto *centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

    contentOpacityEffect_ = new QGraphicsOpacityEffect(centralWidget);
    contentOpacityEffect_->setOpacity(1.0);
    centralWidget->setGraphicsEffect(contentOpacityEffect_);

    themeAnimation_ = new QPropertyAnimation(
        contentOpacityEffect_,
        "opacity",
        this
    );

    themeAnimation_->setDuration(180);

    connect(
        themeAnimation_,
        &QPropertyAnimation::finished,
        this,
        [this]() {
            if (themeFadeOutPhase_) {
                themeManager_.setTheme(pendingTheme_);

                themeFadeOutPhase_ = false;

                themeAnimation_->setDuration(180);
                themeAnimation_->setStartValue(0.0);
                themeAnimation_->setEndValue(1.0);
                themeAnimation_->start();

                return;
            }

            if (pendingTheme_ != themeManager_.currentTheme()) {
                startThemeFadeOut();
                return;
            }

            themeFadeOutPhase_ = true;
        }
    );

    auto *rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *topBar = new QWidget(centralWidget);
    topBar->setObjectName("topBar");
    topBar->setFixedHeight(58);

    auto *topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(12, 0, 20, 0);

    menuButton_ = new QPushButton("☰", topBar);
    menuButton_->setObjectName("menuButton");
    menuButton_->setToolTip("Свернуть или развернуть боковую панель");

    auto *appName = new QLabel("THERMORA", topBar);
    appName->setObjectName("appName");

    topLayout->addWidget(menuButton_);
    topLayout->addWidget(appName);
    topLayout->addStretch();

    rootLayout->addWidget(topBar);

    auto *body = new QWidget(centralWidget);

    auto *bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    sidebar_ = new Sidebar(body);

    auto *contentArea = new QWidget(body);
    contentArea->setObjectName("contentArea");

    auto *contentLayout = new QVBoxLayout(contentArea);
    contentLayout->setContentsMargins(24, 24, 24, 24);

    auto *scrollArea = new QScrollArea(contentArea);
    scrollArea->setObjectName("contentScrollArea");
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    scrollArea->viewport()->setObjectName("contentViewport");

    welcomeScreen_ = new WelcomeScreen;
    projectsPage_ = new ProjectsPage;
    pageStack_ = new QStackedWidget;
    pageStack_->setObjectName("pageStack");

    pageStack_->addWidget(welcomeScreen_);
    pageStack_->addWidget(projectsPage_);

    scrollArea->setWidget(pageStack_);
    contentLayout->addWidget(scrollArea);

    bodyLayout->addWidget(sidebar_);
    bodyLayout->addWidget(contentArea, 1);

    rootLayout->addWidget(body, 1);

    connect(
        this,
        &MainWindow::openHomeRequested,
        this,
        [this]() {
            pageStack_->setCurrentWidget(welcomeScreen_);
            sidebar_->setCurrentPage(Sidebar::Page::Home);
        }
    );

    connect(
        this,
        &MainWindow::openProjectsRequested,
        this,
        [this]() {
            pageStack_->setCurrentWidget(projectsPage_);
            sidebar_->setCurrentPage(Sidebar::Page::Projects);
        }
    );

    connect(
        this,
        &MainWindow::openModelSelectionRequested,
        this,
        [this]() {
            sidebar_->setCurrentPage(Sidebar::Page::Models);
        }
    );

    connect(
        this,
        &MainWindow::openSettingsRequested,
        this,
        [this]() {
            sidebar_->setCurrentPage(Sidebar::Page::Settings);
        }
    );

    connect(
        welcomeScreen_,
        &WelcomeScreen::openProjects,
        this,
        &MainWindow::openProjectsRequested
    );

    connect(
        welcomeScreen_,
        &WelcomeScreen::openModelSelection,
        this,
        &MainWindow::openModelSelectionRequested
    );

    connect(
        welcomeScreen_,
        &WelcomeScreen::openSettings,
        this,
        &MainWindow::openSettingsRequested
    );

    connect(
        projectsPage_,
        &ProjectsPage::createProjectRequested,
        this,
        &MainWindow::openModelSelectionRequested
    );

    connect(
        projectsPage_,
        &ProjectsPage::openProjectRequested,
        this,
        &MainWindow::projectOpenRequested
    );

    connect(
        menuButton_,
        &QPushButton::clicked,
        this,
        [this]() {
            sidebarCollapsed_ = !sidebarCollapsed_;
            updateResponsiveLayout();
        }
    );

    connect(
        sidebar_,
        &Sidebar::openHomeRequested,
        this,
        &MainWindow::openHomeRequested
    );

    connect(
        sidebar_,
        &Sidebar::openProjectsRequested,
        this,
        &MainWindow::openProjectsRequested
    );

    connect(
        sidebar_,
        &Sidebar::openModelSelectionRequested,
        this,
        &MainWindow::openModelSelectionRequested
    );

    connect(
        sidebar_,
        &Sidebar::openSettingsRequested,
        this,
        &MainWindow::openSettingsRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::newProjectRequested,
        this,
        &MainWindow::openModelSelectionRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openProjectRequested,
        this,
        &MainWindow::openProjectsRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openHomeRequested,
        this,
        &MainWindow::openHomeRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openProjectsRequested,
        this,
        &MainWindow::openProjectsRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openModelSelectionRequested,
        this,
        &MainWindow::openModelSelectionRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openResultsRequested,
        this,
        &MainWindow::openResultsRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::openSettingsRequested,
        this,
        &MainWindow::openSettingsRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::aboutRequested,
        this,
        &MainWindow::aboutRequested
    );

    connect(
        appMenuBar_,
        &AppMenuBar::quitRequested,
        this,
        &MainWindow::close
    );

    connect(
        appMenuBar_,
        &AppMenuBar::toggleSidebarRequested,
        this,
        [this]() {
            sidebarCollapsed_ = !sidebarCollapsed_;
            updateResponsiveLayout();
        }
    );

    connect(
        appMenuBar_,
        &AppMenuBar::fullScreenRequested,
        this,
        [this](bool enabled) {
            if (enabled) {
                showFullScreen();
            } else {
                showNormal();
            }
        }
    );

    connect(
        appMenuBar_,
        &AppMenuBar::minimizeWindowRequested,
        this,
        &MainWindow::showMinimized
    );

    connect(
        appMenuBar_,
        &AppMenuBar::maximizeWindowRequested,
        this,
        &MainWindow::showMaximized
    );

    updateResponsiveLayout();
}

void MainWindow::createThemeMenu()
{
    QMenu *viewMenu = nullptr;

    for (QAction *action : appMenuBar_->actions()) {
        if (action->text() == "Вид") {
            viewMenu = action->menu();
            break;
        }
    }

    if (!viewMenu) {
        return;
    }

    viewMenu->addSeparator();

    QMenu *themeMenu = viewMenu->addMenu("Тема");

    auto *themeGroup = new QActionGroup(themeMenu);
    themeGroup->setExclusive(true);

    QAction *lightAction = themeMenu->addAction("Светлая");
    lightAction->setCheckable(true);
    themeGroup->addAction(lightAction);

    QAction *darkAction = themeMenu->addAction("Тёмная");
    darkAction->setCheckable(true);
    themeGroup->addAction(darkAction);

    const bool darkTheme =
        themeManager_.currentTheme() == ThemeManager::Theme::Dark;

    lightAction->setChecked(!darkTheme);
    darkAction->setChecked(darkTheme);

    connect(
        lightAction,
        &QAction::triggered,
        this,
        [this]() {
            animateThemeChange(ThemeManager::Theme::Light);
        }
    );

    connect(
        darkAction,
        &QAction::triggered,
        this,
        [this]() {
            animateThemeChange(ThemeManager::Theme::Dark);
        }
    );
}

void MainWindow::animateThemeChange(ThemeManager::Theme theme)
{
    pendingTheme_ = theme;

    if (themeAnimation_->state() == QAbstractAnimation::Running) {
        return;
    }

    if (themeManager_.currentTheme() == theme) {
        return;
    }

    startThemeFadeOut();
}

void MainWindow::startThemeFadeOut()
{
    themeFadeOutPhase_ = true;

    themeAnimation_->stop();
    themeAnimation_->setDuration(180);
    themeAnimation_->setStartValue(contentOpacityEffect_->opacity());
    themeAnimation_->setEndValue(0.0);
    themeAnimation_->start();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateResponsiveLayout();
}

void MainWindow::updateResponsiveLayout()
{
    const int windowWidth = width();

    const bool compact = windowWidth < 1100 || sidebarCollapsed_;

    sidebar_->setCompact(compact);
}
