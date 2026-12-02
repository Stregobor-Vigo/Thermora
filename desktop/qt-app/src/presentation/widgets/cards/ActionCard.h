
#pragma once

#include <QPushButton>
#include <QString>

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
};
