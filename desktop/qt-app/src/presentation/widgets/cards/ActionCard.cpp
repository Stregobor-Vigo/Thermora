#include "ActionCard.h"

#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QPalette>
#include <QStyle>
#include <QStyleOptionButton>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QtMath>

namespace
{
    class CardIcon final : public QWidget
    {
    public:
        explicit CardIcon(const QString &type, bool primary, QWidget *parent = nullptr)
            : QWidget(parent), type_(type)
        {
            setObjectName("actionCardIcon");
            setProperty("primary", primary);
            setFixedSize(44, 44);
            setAttribute(Qt::WA_TransparentForMouseEvents);
        }

    protected:
        void paintEvent(QPaintEvent *) override
        {
            QPainter painter(this);
            painter.setRenderHint(QPainter::Antialiasing);

            QPen pen(palette().color(QPalette::WindowText));
            pen.setWidthF(2.2);
            pen.setCapStyle(Qt::RoundCap);
            pen.setJoinStyle(Qt::RoundJoin);

            painter.setPen(pen);
            painter.setBrush(Qt::NoBrush);

            if (type_ == "projects") {
                QPainterPath folder;
                folder.moveTo(7, 13);
                folder.lineTo(18, 13);
                folder.lineTo(22, 17);
                folder.lineTo(37, 17);
                folder.lineTo(37, 34);
                folder.lineTo(7, 34);
                folder.closeSubpath();

                painter.drawPath(folder);
                painter.drawLine(7, 19, 37, 19);
            }
            else if (type_ == "create") {
                QPainterPath document;
                document.moveTo(13, 6);
                document.lineTo(27, 6);
                document.lineTo(34, 13);
                document.lineTo(34, 24);
                document.moveTo(27, 6);
                document.lineTo(27, 13);
                document.lineTo(34, 13);

                painter.drawPath(document);
                painter.drawLine(13, 6, 13, 38);
                painter.drawLine(13, 38, 24, 38);
                painter.drawLine(30, 27, 30, 39);
                painter.drawLine(24, 33, 36, 33);
            }
            else if (type_ == "settings") {
                const QPointF center(22, 22);

                for (int i = 0; i < 8; ++i) {
                    const double angle = qDegreesToRadians(i * 45.0);

                    const QPointF inner(
                        center.x() + qCos(angle) * 12,
                        center.y() + qSin(angle) * 12
                    );

                    const QPointF outer(
                        center.x() + qCos(angle) * 17,
                        center.y() + qSin(angle) * 17
                    );

                    painter.drawLine(inner, outer);
                }

                painter.drawEllipse(center, 12, 12);
                painter.drawEllipse(center, 4, 4);
            }
        }

    private:
        QString type_;
    };
}

ActionCard::ActionCard(
    const QString &icon,
    const QString &title,
    const QString &objectName,
    bool primary,
    QWidget *parent
)
    : QPushButton(parent)
{
    setText(title);
    setAccessibleName(title);
    setObjectName(objectName);

    setProperty("class", "actionCard");
    setProperty("primary", primary);

    setCursor(Qt::PointingHandCursor);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 20, 18, 20);
    layout->setSpacing(12);
    layout->setAlignment(Qt::AlignCenter);

    auto *iconWidget = new CardIcon(icon, primary, this);
    layout->addWidget(iconWidget, 0, Qt::AlignCenter);

    auto *titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("actionCardTitle");
    titleLabel->setProperty("primary", primary);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    layout->addWidget(titleLabel);

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumHeight(160);
    setMaximumHeight(180);
}

void ActionCard::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QStyleOptionButton option;
    initStyleOption(&option);
    option.text.clear();

    QPainter painter(this);
    style()->drawControl(
        QStyle::CE_PushButton,
        &option,
        &painter,
        this
    );
}
