
#include "ActionCard.h"

#include <QSizePolicy>

ActionCard::ActionCard(
    const QString &icon,
    const QString &title,
    const QString &objectName,
    bool primary,
    QWidget *parent
)
    : QPushButton(icon + "\n\n" + title, parent)
{
    setObjectName(objectName);
    setProperty("class", "actionCard");
    setCursor(Qt::PointingHandCursor);

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    if (primary) {
        setStyleSheet(R"(
            QPushButton {
                background-color: #176DA5;
                color: #FFFFFF;
                border: 1px solid #176DA5;
                border-radius: 12px;
                padding: 24px;
                font-size: 17px;
                font-weight: 600;
                text-align: center;
                min-height: 100px;
            }

            QPushButton:hover {
                background-color: #125A8A;
            }
        )");
    } else {
        setStyleSheet(R"(
            QPushButton {
                background-color: #FFFFFF;
                color: #173B60;
                border: 1px solid #DCE5EE;
                border-radius: 12px;
                padding: 24px;
                font-size: 17px;
                font-weight: 600;
                text-align: center;
                min-height: 100px;
            }

            QPushButton:hover {
                background-color: #F0F7FD;
                border: 1px solid #3684C1;
            }
        )");
    }
}
