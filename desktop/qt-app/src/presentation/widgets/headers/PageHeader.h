
#pragma once

#include <QWidget>
#include <QString>

class QLabel;

class PageHeader final : public QWidget
{
public:
    explicit PageHeader(
        const QString &title,
        const QString &subtitle,
        const QString &titleObjectName,
        const QString &subtitleObjectName,
        Qt::Alignment alignment = Qt::AlignLeft,
        QWidget *parent = nullptr
    );

private:
    QLabel *titleLabel_ = nullptr;
    QLabel *subtitleLabel_ = nullptr;
};
