
#pragma once

#include <QWidget>

class QBoxLayout;
class QResizeEvent;

class WelcomeScreen final : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeScreen(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

    signals:
        void openProjects();
    void openModelSelection();
    void openSettings();

private:
    QBoxLayout *actionsLayout_ = nullptr;
};
