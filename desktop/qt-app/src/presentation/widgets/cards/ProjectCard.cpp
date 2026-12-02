
#include "ProjectCard.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QVBoxLayout>

namespace
{
class FolderIcon final : public QWidget
{
public:
    explicit FolderIcon(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setFixedSize(44, 44);
        setObjectName("projectFolderIcon");
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        const QColor color = palette().color(QPalette::Highlight);

        painter.setPen(Qt::NoPen);
        painter.setBrush(color);

        QPainterPath path;
        path.moveTo(7, 13);
        path.lineTo(18, 13);
        path.lineTo(22, 17);
        path.lineTo(37, 17);
        path.quadTo(39, 17, 39, 19);
        path.lineTo(39, 33);
        path.quadTo(39, 36, 36, 36);
        path.lineTo(8, 36);
        path.quadTo(5, 36, 5, 33);
        path.lineTo(5, 16);
        path.quadTo(5, 13, 7, 13);
        path.closeSubpath();

        painter.drawPath(path);
    }
};
}

ProjectCard::ProjectCard(
    const QString &title,
    const QString &description,
    const QString &lastModified,
    QWidget *parent
)
    : QFrame(parent)
{
    setObjectName("projectCard");
    setFrameShape(QFrame::NoFrame);
    setMinimumHeight(112);

    auto *rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(20, 16, 20, 16);
    rootLayout->setSpacing(18);

    auto *icon = new FolderIcon(this);
    rootLayout->addWidget(icon, 0, Qt::AlignVCenter);

    auto *infoLayout = new QVBoxLayout;
    infoLayout->setSpacing(6);

    titleLabel_ = new QLabel(title, this);
    titleLabel_->setObjectName("projectCardTitle");

    descriptionLabel_ = new QLabel(description, this);
    descriptionLabel_->setObjectName("projectCardDescription");
    descriptionLabel_->setWordWrap(true);

    infoLayout->addWidget(titleLabel_);
    infoLayout->addWidget(descriptionLabel_);

    rootLayout->addLayout(infoLayout, 1);

    auto *rightLayout = new QVBoxLayout;
    rightLayout->setSpacing(8);
    rightLayout->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    lastModifiedLabel_ = new QLabel(lastModified, this);
    lastModifiedLabel_->setObjectName("projectCardDate");
    lastModifiedLabel_->setAlignment(Qt::AlignRight);

    auto *openButton = new QPushButton("Открыть", this);
    openButton->setObjectName("projectOpenButton");
    openButton->setCursor(Qt::PointingHandCursor);
    openButton->setMinimumHeight(34);

    rightLayout->addWidget(lastModifiedLabel_);
    rightLayout->addWidget(openButton);

    rootLayout->addLayout(rightLayout);

    connect(openButton, &QPushButton::clicked,
            this, &ProjectCard::openRequested);
}

void ProjectCard::setTitle(const QString &title)
{
    titleLabel_->setText(title);
}

void ProjectCard::setDescription(const QString &description)
{
    descriptionLabel_->setText(description);
}

void ProjectCard::setLastModified(const QString &lastModified)
{
    lastModifiedLabel_->setText(lastModified);
}
