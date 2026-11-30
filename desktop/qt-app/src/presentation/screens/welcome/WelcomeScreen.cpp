
#include "WelcomeScreen.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QBoxLayout>
#include <QResizeEvent>
#include <QSizePolicy>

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

        QPushButton.actionCard {
            background-color: #FFFFFF;
            color: #173B60;
            border: 1px solid #DCE5EE;
            border-radius: 12px;
            padding: 24px;
            font-size: 17px;
            font-weight: 600;
            text-align: center;
            min-height: 100px;
        }

        QPushButton.actionCard:hover {
            background-color: #F0F7FD;
            border: 1px solid #3684C1;
        }

        QPushButton#newProjectButton {
            background-color: #176DA5;
            color: #FFFFFF;
            border: 1px solid #176DA5;
        }

        QPushButton#newProjectButton:hover {
            background-color: #125A8A;
        }
    )");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 30, 24, 30);
    rootLayout->setSpacing(18);

    rootLayout->addStretch(2);

    auto *title = new QLabel("THERMORA", this);
    title->setObjectName("welcomeTitle");
    title->setAlignment(Qt::AlignCenter);

    auto *subtitle = new QLabel(
        "Инженерная платформа теплового моделирования",
        this
    );
    subtitle->setObjectName("welcomeSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    rootLayout->addWidget(title);
    rootLayout->addWidget(subtitle);

    rootLayout->addSpacing(45);

    auto *sectionTitle = new QLabel("Начало работы", this);
    sectionTitle->setObjectName("sectionTitle");
    sectionTitle->setAlignment(Qt::AlignCenter);

    rootLayout->addWidget(sectionTitle);

    actionsLayout_ = new QBoxLayout(QBoxLayout::LeftToRight);
    actionsLayout_->setObjectName("welcomeActionsLayout");
    actionsLayout_->setSpacing(18);

    auto *projectsButton = new QPushButton("▤\n\nМои проекты", this);
    projectsButton->setObjectName("projectsButton");
    projectsButton->setProperty("class", "actionCard");
    projectsButton->setCursor(Qt::PointingHandCursor);
    projectsButton->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    auto *newProjectButton = new QPushButton(
        "＋\n\nСоздать проект",
        this
    );
    newProjectButton->setObjectName("newProjectButton");
    newProjectButton->setProperty("class", "actionCard");
    newProjectButton->setCursor(Qt::PointingHandCursor);
    newProjectButton->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    auto *settingsButton = new QPushButton("⚙\n\nНастройки", this);
    settingsButton->setObjectName("settingsButton");
    settingsButton->setProperty("class", "actionCard");
    settingsButton->setCursor(Qt::PointingHandCursor);
    settingsButton->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    actionsLayout_->addWidget(projectsButton);
    actionsLayout_->addWidget(newProjectButton);
    actionsLayout_->addWidget(settingsButton);

    rootLayout->addLayout(actionsLayout_);
    rootLayout->addStretch(3);

    connect(projectsButton, &QPushButton::clicked,
            this, &WelcomeScreen::openProjects);

    connect(newProjectButton, &QPushButton::clicked,
            this, &WelcomeScreen::openModelSelection);

    connect(settingsButton, &QPushButton::clicked,
            this, &WelcomeScreen::openSettings);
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
