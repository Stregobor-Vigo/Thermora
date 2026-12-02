
#include "Sidebar.h"

#include <QButtonGroup>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QList>
#include <QString>
#include <QStyle>

Sidebar::Sidebar(QWidget *parent)
    : QFrame(parent)
{
    setObjectName("sidebar");
    setFixedWidth(230);

    createNavigation();
    setCompact(false);
}

void Sidebar::createNavigation()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 12, 10, 12);
    layout->setSpacing(8);

    logo_ = new QLabel("❖ THERMORA", this);
    logo_->setObjectName("sidebarLogo");
    logo_->setAlignment(Qt::AlignCenter);

    layout->addWidget(logo_);

    homeButton_ = new QPushButton("⌂  Главная", this);
    homeButton_->setObjectName("homeButton");

    projectsButton_ = new QPushButton("▤  Мои проекты", this);
    projectsButton_->setObjectName("projectsButton");

    modelsButton_ = new QPushButton("◈  Выбор модели", this);
    modelsButton_->setObjectName("modelsButton");

    settingsButton_ = new QPushButton("⚙  Настройки", this);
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

    connect(
        projectsButton_,
        &QPushButton::clicked,
        this,
        &Sidebar::openProjectsRequested
    );

    connect(
        modelsButton_,
        &QPushButton::clicked,
        this,
        &Sidebar::openModelSelectionRequested
    );

    connect(
        settingsButton_,
        &QPushButton::clicked,
        this,
        &Sidebar::openSettingsRequested
    );
}

void Sidebar::setCompact(bool compact)
{
    if (compact_ == compact) {
        return;
    }

    compact_ = compact;

    setFixedWidth(compact_ ? 80 : 230);

    updateButtonTexts();
}

bool Sidebar::isCompact() const
{
    return compact_;
}

void Sidebar::updateButtonTexts()
{
    const QList<QPushButton *> buttons = {
        homeButton_,
        projectsButton_,
        modelsButton_,
        settingsButton_
    };

    if (compact_) {
        logo_->setText("❖");

        homeButton_->setText("⌂");
        projectsButton_->setText("▤");
        modelsButton_->setText("◈");
        settingsButton_->setText("⚙");

        homeButton_->setToolTip("Главная");
        projectsButton_->setToolTip("Мои проекты");
        modelsButton_->setToolTip("Выбор модели");
        settingsButton_->setToolTip("Настройки");
    } else {
        logo_->setText("❖ THERMORA");

        homeButton_->setText("⌂  Главная");
        projectsButton_->setText("▤  Мои проекты");
        modelsButton_->setText("◈  Выбор модели");
        settingsButton_->setText("⚙  Настройки");

        homeButton_->setToolTip("");
        projectsButton_->setToolTip("");
        modelsButton_->setToolTip("");
        settingsButton_->setToolTip("");
    }

    for (auto *button : buttons) {
        button->setProperty("compact", compact_);

        button->style()->unpolish(button);
        button->style()->polish(button);
        button->update();
    }
}
