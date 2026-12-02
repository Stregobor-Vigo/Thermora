#pragma once

#include <QFrame>

class QLabel;
class QPushButton;
class QPaintEvent;

class Sidebar final : public QFrame {
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

    void setCompact(bool compact);
    bool isCompact() const;

signals:
    void openProjectsRequested();
    void openModelSelectionRequested();
    void openSettingsRequested();

private:
    void createNavigation();
    void updateButtonTexts();

    QLabel *logo_ = nullptr;
    QPushButton *homeButton_ = nullptr;
    QPushButton *projectsButton_ = nullptr;
    QPushButton *modelsButton_ = nullptr;
    QPushButton *settingsButton_ = nullptr;

    bool compact_ = false;
};
