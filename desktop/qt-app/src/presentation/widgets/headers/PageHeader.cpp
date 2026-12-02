
#include "PageHeader.h"

#include <QLabel>
#include <QVBoxLayout>

PageHeader::PageHeader(
    const QString &title,
    const QString &subtitle,
    const QString &titleObjectName,
    const QString &subtitleObjectName,
    Qt::Alignment alignment,
    QWidget *parent
)
    : QWidget(parent)
{
    setObjectName("pageHeader");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(18);

    titleLabel_ = new QLabel(title, this);
    titleLabel_->setObjectName(titleObjectName);
    titleLabel_->setAlignment(alignment);

    subtitleLabel_ = new QLabel(subtitle, this);
    subtitleLabel_->setObjectName(subtitleObjectName);
    subtitleLabel_->setAlignment(alignment);
    subtitleLabel_->setWordWrap(true);

    layout->addWidget(titleLabel_);
    layout->addWidget(subtitleLabel_);
}
