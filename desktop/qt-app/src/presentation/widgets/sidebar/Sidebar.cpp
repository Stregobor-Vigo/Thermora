
#include "Sidebar.h"

#include <QButtonGroup>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QStyleOptionButton>
#include <QStyle>
#include <QList>

class SidebarIcon final : public QWidget {
public:
    enum Type {
        Home,
        Projects,
        Models,
        Settings
    };

    explicit SidebarIcon(Type type, QWidget *parent = nullptr)
        : QWidget(parent), type_(type) {
        setFixedSize(22, 22);
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        QColor color = palette().color(QPalette::ButtonText);
        p.setPen(QPen(color, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);

        switch (type_) {
        case Home: {
            QPainterPath roof;
            roof.moveTo(3, 10);
            roof.lineTo(11, 3);
            roof.lineTo(19, 10);
            p.drawPath(roof);
            p.drawRoundedRect(5, 9, 12, 10, 1, 1);
            p.drawLine(9, 19, 9, 13);
            p.drawLine(13, 19, 13, 13);
            break;
        }

        case Projects:
            p.drawRoundedRect(2, 5, 18, 14, 2, 2);
            p.drawLine(2, 9, 20, 9);
            p.drawLine(7, 5, 9, 3);
            p.drawLine(9, 3, 14, 3);
            p.drawLine(14, 3, 16, 5);
            break;

        case Models: {
            QPainterPath cube;
            cube.moveTo(11, 2);
            cube.lineTo(20, 7);
            cube.lineTo(20, 16);
            cube.lineTo(11, 21);
            cube.lineTo(2, 16);
            cube.lineTo(2, 7);
            cube.closeSubpath();
            p.drawPath(cube);
            p.drawLine(2, 7, 11, 12);
            p.drawLine(20, 7, 11, 12);
            p.drawLine(11, 12, 11, 21);
            break;
        }

        case Settings:
            p.drawEllipse(QPointF(11, 11), 4, 4);
            for (int i = 0; i < 8; ++i) {
                p.save();
                p.translate(11, 11);
                p.rotate(i * 45);
                p.drawLine(0, -6, 0, -10);
                p.restore();
            }
            p.drawEllipse(QPointF(11, 11), 9, 9);
            break;
        }
    }

private:
    Type type_;
};

class SidebarNavButton final : public QPushButton {
public:
    SidebarNavButton(const QString &text, SidebarIcon::Type icon,
                     const QString &name, QWidget *parent = nullptr)
        : QPushButton(parent) {
        setObjectName(name);
        setProperty("class", "navButton");
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setMinimumHeight(44);

        auto *boxLayout = new QHBoxLayout(this);
        boxLayout->setContentsMargins(12, 0, 8, 0);
        boxLayout->setSpacing(12);

        icon_ = new SidebarIcon(icon, this);
        label_ = new QLabel(text, this);
        label_->setAttribute(Qt::WA_TransparentForMouseEvents);
        label_->setObjectName("navButtonLabel");

        boxLayout->addWidget(icon_);
        boxLayout->addWidget(label_);
        boxLayout->addStretch();
    }

    void setCompact(bool compact) {
        auto *boxLayout = qobject_cast<QHBoxLayout *>(layout());

        label_->setVisible(!compact);

        if (compact) {
            if (boxLayout->count() > 2) {
                delete boxLayout->takeAt(2);
            }

            boxLayout->setContentsMargins(0, 0, 0, 0);
            boxLayout->setAlignment(Qt::AlignCenter);
        } else {
            if (boxLayout->count() == 2) {
                boxLayout->addStretch();
            }

            boxLayout->setContentsMargins(12, 0, 8, 0);
            boxLayout->setAlignment(Qt::AlignVCenter);
        }

        icon_->update();
    }

private:
    SidebarIcon *icon_ = nullptr;
    QLabel *label_ = nullptr;
};

Sidebar::Sidebar(QWidget *parent) : QFrame(parent) {
    setObjectName("sidebar");
    setFixedWidth(230);
    createNavigation();
}

void Sidebar::createNavigation() {
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 12, 10, 12);
    layout->setSpacing(8);

    logo_ = new QLabel("THERMORA", this);
    logo_->setObjectName("sidebarLogo");
    logo_->setAlignment(Qt::AlignCenter);
    layout->addWidget(logo_);

    homeButton_ = new SidebarNavButton(
        "Главная", SidebarIcon::Home, "homeButton", this);

    projectsButton_ = new SidebarNavButton(
        "Мои проекты", SidebarIcon::Projects, "projectsButton", this);

    modelsButton_ = new SidebarNavButton(
        "Выбор модели", SidebarIcon::Models, "modelsButton", this);

    settingsButton_ = new SidebarNavButton(
        "Настройки", SidebarIcon::Settings, "settingsButton", this);

    const QList<QPushButton *> buttons = {
        homeButton_,
        projectsButton_,
        modelsButton_,
        settingsButton_
    };

    auto *navigationGroup = new QButtonGroup(this);
    navigationGroup->setExclusive(true);

    for (auto *button : buttons) {
        navigationGroup->addButton(button);
        layout->addWidget(button);
    }

    homeButton_->setChecked(true);
    layout->addStretch();

    connect(homeButton_, &QPushButton::clicked,
            this, &Sidebar::openHomeRequested);

    connect(projectsButton_, &QPushButton::clicked,
            this, &Sidebar::openProjectsRequested);

    connect(modelsButton_, &QPushButton::clicked,
            this, &Sidebar::openModelSelectionRequested);

    connect(settingsButton_, &QPushButton::clicked,
            this, &Sidebar::openSettingsRequested);
}

void Sidebar::setCurrentPage(Page page) {
    switch (page) {
    case Page::Home:
        homeButton_->setChecked(true);
        break;

    case Page::Projects:
        projectsButton_->setChecked(true);
        break;

    case Page::Models:
        modelsButton_->setChecked(true);
        break;

    case Page::Settings:
        settingsButton_->setChecked(true);
        break;
    }
}

void Sidebar::setCompact(bool compact) {
    if (compact_ == compact)
        return;

    compact_ = compact;

    setFixedWidth(compact_ ? 80 : 230);

    updateButtonTexts();
}

bool Sidebar::isCompact() const {
    return compact_;
}

void Sidebar::updateButtonTexts() {
    auto *home = static_cast<SidebarNavButton *>(homeButton_);
    auto *projects = static_cast<SidebarNavButton *>(projectsButton_);
    auto *models = static_cast<SidebarNavButton *>(modelsButton_);
    auto *settings = static_cast<SidebarNavButton *>(settingsButton_);

    home->setCompact(compact_);
    projects->setCompact(compact_);
    models->setCompact(compact_);
    settings->setCompact(compact_);

    logo_->setText(compact_ ? "T" : "THERMORA");

    homeButton_->setToolTip(compact_ ? "Главная" : "");
    projectsButton_->setToolTip(compact_ ? "Мои проекты" : "");
    modelsButton_->setToolTip(compact_ ? "Выбор модели" : "");
    settingsButton_->setToolTip(compact_ ? "Настройки" : "");
}
