
#pragma once

#include <QWidget>

class QBoxLayout;
class QResizeEvent;

class WelcomeScreen final : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeScreen(QWidget *parent = nullptr);

    signals:
        void openProjects();
    void openModelSelection();
    void openSettings();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QBoxLayout *actionsLayout_ = nullptr;
};
