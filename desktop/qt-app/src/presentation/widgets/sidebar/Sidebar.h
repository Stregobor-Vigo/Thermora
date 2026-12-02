#pragma once

#include <QFrame>

class QLabel;
class QPushButton;

class Sidebar final : public QFrame {
    Q_OBJECT

public:
    enum class Page {
        Home,
        Projects,
        Models,
        Settings
    };

    explicit Sidebar(QWidget *parent = nullptr);

    void setCompact(bool compact);
    bool isCompact() const;
    void setCurrentPage(Page page);

signals:
    void openHomeRequested();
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
