#pragma once

#include <QWidget>
#include <QVector>
#include <QString>

class QLineEdit;
class ProjectCard;

class ProjectsPage final : public QWidget
{
    Q_OBJECT

public:
    explicit ProjectsPage(QWidget *parent = nullptr);

signals:
    void openProjectRequested(const QString &projectName);
    void createProjectRequested();

private:
    void filterProjects(const QString &query);

    QLineEdit *searchField_ = nullptr;
    QVector<ProjectCard *> projectCards_;
};
