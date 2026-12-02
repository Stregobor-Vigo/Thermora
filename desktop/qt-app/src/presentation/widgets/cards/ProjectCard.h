#pragma once

#include <QFrame>
#include <QString>

class QLabel;
class QPushButton;

class ProjectCard final : public QFrame
{
    Q_OBJECT

public:
    explicit ProjectCard(
        const QString &title,
        const QString &description,
        const QString &lastModified,
        QWidget *parent = nullptr
    );

    void setTitle(const QString &title);
    void setDescription(const QString &description);
    void setLastModified(const QString &lastModified);

signals:
    void openRequested();

private:
    QLabel *titleLabel_ = nullptr;
    QLabel *descriptionLabel_ = nullptr;
    QLabel *lastModifiedLabel_ = nullptr;
};
