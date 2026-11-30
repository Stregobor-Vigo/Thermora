
#include "MainWindow.h"

#include "../screens/welcome/WelcomeScreen.h"

#include <QWidget>
#include <QFrame>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QResizeEvent>
#include <QButtonGroup>
#include <QList>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Thermora Desktop");
    resize(1200, 800);
    setMinimumSize(420, 560);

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

    centralWidget_ = new QWidget(this);
    centralWidget_->setObjectName("centralWidget");
    setCentralWidget(centralWidget_);

    auto *rootLayout = new QVBoxLayout(centralWidget_);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *topBar = new QWidget(centralWidget_);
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

    auto *body = new QWidget(centralWidget_);

    auto *bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    createSidebar();

    auto *contentArea = new QWidget(body);
    contentArea->setObjectName("contentArea");

    auto *contentLayout = new QVBoxLayout(contentArea);
    contentLayout->setContentsMargins(24, 24, 24, 24);

    auto *welcomeScreen = new WelcomeScreen(contentArea);
    contentLayout->addWidget(welcomeScreen);

    bodyLayout->addWidget(sidebar_);
    bodyLayout->addWidget(contentArea, 1);

    rootLayout->addWidget(body, 1);

    connect(menuButton_, &QPushButton::clicked,
            this, [this]() {
        sidebarCollapsed_ = !sidebarCollapsed_;
        updateResponsiveLayout();
    });

    updateResponsiveLayout();
}

void MainWindow::createSidebar()
{
    auto *sidebarFrame = new QFrame(centralWidget_);
    sidebarFrame->setObjectName("sidebar");

    sidebar_ = sidebarFrame;

    auto *layout = new QVBoxLayout(sidebar_);
    layout->setContentsMargins(10, 12, 10, 12);
    layout->setSpacing(8);

    sidebarLogo_ = new QLabel("❖ THERMORA", sidebar_);
    sidebarLogo_->setObjectName("sidebarLogo");
    sidebarLogo_->setAlignment(Qt::AlignCenter);

    layout->addWidget(sidebarLogo_);

    homeButton_ = new QPushButton("⌂  Главная", sidebar_);
    homeButton_->setObjectName("homeButton");

    projectsButton_ = new QPushButton("▤  Мои проекты", sidebar_);
    projectsButton_->setObjectName("projectsButton");

    modelsButton_ = new QPushButton("◈  Выбор модели", sidebar_);
    modelsButton_->setObjectName("modelsButton");

    settingsButton_ = new QPushButton("⚙  Настройки", sidebar_);
    settingsButton_->setObjectName("settingsButton");

    const QList<QPushButton *> buttons = {
        homeButton_,
        projectsButton_,
        modelsButton_,
        settingsButton_
    };

    auto *navigationGroup = new QButtonGroup(this);
    navigationGroup->setExclusive(true);

    for (auto *button : buttons) {
        button->setProperty("class", "navButton");
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);

        navigationGroup->addButton(button);
        layout->addWidget(button);
    }

    homeButton_->setChecked(true);

    layout->addStretch();

    connect(navigationGroup,
            QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this,
            [this](QAbstractButton *button) {
        if (button == projectsButton_) {
            emit openProjectsRequested();
        } else if (button == modelsButton_) {
            emit openModelSelectionRequested();
        } else if (button == settingsButton_) {
            emit openSettingsRequested();
        }
    });
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateResponsiveLayout();
}

void MainWindow::updateResponsiveLayout()
{
    const int windowWidth = width();

    if (windowWidth < 1100 || sidebarCollapsed_) {
        sidebar_->setFixedWidth(80);
    } else {
        sidebar_->setFixedWidth(230);
    }

    updateSidebarButtonTexts();
}

void MainWindow::updateSidebarButtonTexts()
{
    const bool compact = sidebar_->width() == 80;

    const QList<QPushButton *> buttons = {
        homeButton_,
        projectsButton_,
        modelsButton_,
        settingsButton_
    };

    if (compact) {
        sidebarLogo_->setText("❖");

        homeButton_->setText("⌂");
        projectsButton_->setText("▤");
        modelsButton_->setText("◈");
        settingsButton_->setText("⚙");

        homeButton_->setToolTip("Главная");
        projectsButton_->setToolTip("Мои проекты");
        modelsButton_->setToolTip("Выбор модели");
        settingsButton_->setToolTip("Настройки");

        for (auto *button : buttons) {
            button->setStyleSheet(
                "text-align: center; padding: 12px 0px;"
            );
        }
    } else {
        sidebarLogo_->setText("❖ THERMORA");

        homeButton_->setText("⌂  Главная");
        projectsButton_->setText("▤  Мои проекты");
        modelsButton_->setText("◈  Выбор модели");
        settingsButton_->setText("⚙  Настройки");

        homeButton_->setToolTip("");
        projectsButton_->setToolTip("");
        modelsButton_->setToolTip("");
        settingsButton_->setToolTip("");

        for (auto *button : buttons) {
            button->setStyleSheet(
                "text-align: left; padding: 12px;"
            );
        }
    }
}
