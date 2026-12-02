#include "WelcomeScreen.h"

#include "../../widgets/cards/ActionCard.h"
#include "../../widgets/headers/PageHeader.h"

#include <QBoxLayout>
#include <QLabel>
#include <QResizeEvent>
#include <QVBoxLayout>

WelcomeScreen::WelcomeScreen(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("welcomeScreen");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 30, 24, 30);
    rootLayout->setSpacing(18);

    rootLayout->addStretch(2);

    auto *pageHeader = new PageHeader(
        "THERMORA",
        "Инженерная платформа теплового моделирования",
        "welcomeTitle",
        "welcomeSubtitle",
        Qt::AlignCenter,
        this
    );

    rootLayout->addWidget(pageHeader);

    rootLayout->addSpacing(45);

    auto *sectionTitle = new QLabel("Начало работы", this);
    sectionTitle->setObjectName("sectionTitle");
    sectionTitle->setAlignment(Qt::AlignCenter);

    rootLayout->addWidget(sectionTitle);

    actionsLayout_ = new QBoxLayout(QBoxLayout::LeftToRight);
    actionsLayout_->setObjectName("welcomeActionsLayout");
    actionsLayout_->setContentsMargins(0, 0, 0, 0);
    actionsLayout_->setSpacing(20);

    auto *projectsButton = new ActionCard(
        "projects",
        "Мои проекты",
        "projectsButton",
        false,
        this
    );

    auto *newProjectButton = new ActionCard(
        "create",
        "Создать проект",
        "newProjectButton",
        true,
        this
    );

    auto *settingsButton = new ActionCard(
        "settings",
        "Настройки",
        "settingsButton",
        false,
        this
    );

    projectsButton->setFixedHeight(160);
    newProjectButton->setFixedHeight(160);
    settingsButton->setFixedHeight(160);

    actionsLayout_->addWidget(projectsButton);
    actionsLayout_->addWidget(newProjectButton);
    actionsLayout_->addWidget(settingsButton);

    rootLayout->addLayout(actionsLayout_);
    rootLayout->addStretch(3);

    connect(
        projectsButton,
        &QPushButton::clicked,
        this,
        &WelcomeScreen::openProjects
    );

    connect(
        newProjectButton,
        &QPushButton::clicked,
        this,
        &WelcomeScreen::openModelSelection
    );

    connect(
        settingsButton,
        &QPushButton::clicked,
        this,
        &WelcomeScreen::openSettings
    );

    actionsLayout_->setDirection(
        width() < 850
            ? QBoxLayout::TopToBottom
            : QBoxLayout::LeftToRight
    );
}

void WelcomeScreen::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    if (actionsLayout_) {
        const bool narrow = event->size().width() < 850;

        actionsLayout_->setDirection(
            narrow
                ? QBoxLayout::TopToBottom
                : QBoxLayout::LeftToRight
        );

        setMinimumHeight(narrow ? 850 : 0);
    }
}