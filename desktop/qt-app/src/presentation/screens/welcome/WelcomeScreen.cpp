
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

    setStyleSheet(R"(
        QWidget#welcomeScreen {
            background-color: #F3F6FA;
        }

        QLabel#welcomeTitle {
            color: #123B63;
            font-size: 34px;
            font-weight: 700;
        }

        QLabel#welcomeSubtitle {
            color: #64788D;
            font-size: 16px;
        }

        QLabel#sectionTitle {
            color: #173B60;
            font-size: 20px;
            font-weight: 600;
        }
    )");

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
    actionsLayout_->setSpacing(18);

    auto *projectsButton = new ActionCard(
        "▤",
        "Мои проекты",
        "projectsButton",
        false,
        this
    );

    auto *newProjectButton = new ActionCard(
        "＋",
        "Создать проект",
        "newProjectButton",
        true,
        this
    );

    auto *settingsButton = new ActionCard(
        "⚙",
        "Настройки",
        "settingsButton",
        false,
        this
    );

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
}

void WelcomeScreen::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    if (actionsLayout_) {
        if (width() < 650) {
            actionsLayout_->setDirection(QBoxLayout::TopToBottom);
        } else {
            actionsLayout_->setDirection(QBoxLayout::LeftToRight);
        }
    }
}
