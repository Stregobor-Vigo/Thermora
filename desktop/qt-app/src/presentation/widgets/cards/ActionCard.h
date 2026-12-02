#pragma once

#include <QPushButton>
#include <QString>

class QPaintEvent;

class ActionCard final : public QPushButton
{
public:
    explicit ActionCard(
        const QString &icon,
        const QString &title,
        const QString &objectName,
        bool primary = false,
        QWidget *parent = nullptr
    );

protected:
    void paintEvent(QPaintEvent *event) override;
};
