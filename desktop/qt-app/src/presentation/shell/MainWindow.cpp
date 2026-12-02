
#include "MainWindow.h"

#include "../screens/welcome/WelcomeScreen.h"
#include "../widgets/sidebar/Sidebar.h"
#include "../widgets/menu/AppMenuBar.h"

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Thermora");
    resize(1200, 800);
    setMinimumSize(420, 560);

    appMenuBar_ = new AppMenuBar(this);
    setMenuBar(appMenuBar_);

    setStyleSheet(R"(
        QMainWindow {
            background-color: #F3F6FA;
        }

        QWidget#topBar {
            background-color: #FFFFFF;
            border-bottom: 1px solid #E5EAF0;
        }

        QLabel#appName {
            color: #173B60;
            font-size: 17px;
            font-weight: 700;
        }

        QPushButton#menuButton {
            background-color: transparent;
            color: #24496D;
            border: none;
            border-radius: 7px;
            font-size: 22px;
            min-width: 40px;
            min-height: 40px;
        }

        QPushButton#menuButton:hover {
            background-color: #EAF1F8;
        }

        QFrame#sidebar {
            background-color: #123B63;
            border: none;
        }

        QLabel#sidebarLogo {
            color: white;
            font-size: 19px;
            font-weight: 700;
            padding: 14px 8px;
        }

        QPushButton.navButton {
            background-color: transparent;
            color: #D8E6F3;
            border: none;
            border-radius: 7px;
            text-align: left;
            padding: 12px;
            font-size: 14px;
            min-height: 24px;
        }

        QPushButton.navButton:hover {
            background-color: #24547F;
            color: white;
        }

        QPushButton.navButton:checked {
            background-color: #2C6598;
            color: white;
        }

        QWidget#contentArea {
            background-color: #F3F6FA;
        }
    )");

    auto *centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralWidget");
    setCentralWidget(centralWidget);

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

    auto *welcomeScreen = new WelcomeScreen(contentArea);
    contentLayout->addWidget(welcomeScreen);

    bodyLayout->addWidget(sidebar_);
    bodyLayout->addWidget(contentArea, 1);

    rootLayout->addWidget(body, 1);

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
        menuButton_,
        &QPushButton::clicked,
        this,
        [this]() {
            sidebarCollapsed_ = !sidebarCollapsed_;
            updateResponsiveLayout();
        }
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
