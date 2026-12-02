#include "ProjectsPage.h"

#include "../../widgets/cards/ProjectCard.h"
#include "../../widgets/headers/PageHeader.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

ProjectsPage::ProjectsPage(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("projectsPage");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(24, 30, 24, 30);
    rootLayout->setSpacing(22);

    auto *header = new PageHeader(
        "Мои проекты",
        "Создавайте, открывайте и управляйте проектами Thermora",
        "projectsTitle",
        "projectsSubtitle",
        Qt::AlignLeft,
        this
    );

    rootLayout->addWidget(header);

    auto *toolbarLayout = new QHBoxLayout;
    toolbarLayout->setSpacing(12);

    searchField_ = new QLineEdit(this);
    searchField_->setObjectName("projectsSearchField");
    searchField_->setPlaceholderText("Поиск проектов...");
    searchField_->setClearButtonEnabled(true);
    searchField_->setMinimumHeight(42);

    auto *createButton = new QPushButton("＋  Новый проект", this);
    createButton->setObjectName("createProjectButton");
    createButton->setMinimumHeight(42);
    createButton->setCursor(Qt::PointingHandCursor);

    toolbarLayout->addWidget(searchField_, 1);
    toolbarLayout->addWidget(createButton);

    rootLayout->addLayout(toolbarLayout);

    auto *sectionTitle = new QLabel("Недавние проекты", this);
    sectionTitle->setObjectName("projectsSectionTitle");
    rootLayout->addWidget(sectionTitle);

    auto *cardsLayout = new QVBoxLayout;
    cardsLayout->setSpacing(12);

    const struct DemoProject {
        QString name;
        QString description;
        QString date;
    } demoProjects[] = {
        {
            "Система охлаждения корпуса",
            "Тепловое моделирование электронного корпуса",
            "Изменён: 02.12.2026"
        },
        {
            "Тестовая модель",
            "Демонстрационный проект Thermora",
            "Изменён: 28.11.2026"
        }
    };

    for (const auto &project : demoProjects) {
        auto *card = new ProjectCard(
            project.name,
            project.description,
            project.date,
            this
        );

        projectCards_.append(card);
        cardsLayout->addWidget(card);

        connect(card, &ProjectCard::openRequested,
                this, [this, name = project.name]() {
                    emit openProjectRequested(name);
                });
    }

    rootLayout->addLayout(cardsLayout);
    rootLayout->addStretch();

    connect(searchField_, &QLineEdit::textChanged,
            this, &ProjectsPage::filterProjects);

    connect(createButton, &QPushButton::clicked,
            this, &ProjectsPage::createProjectRequested);
}

void ProjectsPage::filterProjects(const QString &query)
{
    const QString normalizedQuery = query.trimmed();

    for (auto *card : projectCards_) {
        const bool matches =
            card->findChild<QLabel *>("projectCardTitle")
                ->text()
                .contains(normalizedQuery, Qt::CaseInsensitive);

        card->setVisible(matches);
    }
}
