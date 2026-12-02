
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
    setProperty("primary", primary);

    setCursor(Qt::PointingHandCursor);

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );
}
