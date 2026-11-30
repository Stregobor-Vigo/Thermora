
#pragma once

#include <QMainWindow>

class QWidget;
class QPushButton;
class QLabel;
class QResizeEvent;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    signals:
        void openProjectsRequested();
    void openModelSelectionRequested();
    void openSettingsRequested();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void createSidebar();
    void updateResponsiveLayout();
    void updateSidebarButtonTexts();

    QWidget *centralWidget_ = nullptr;
    QWidget *sidebar_ = nullptr;

    QLabel *sidebarLogo_ = nullptr;

    QPushButton *menuButton_ = nullptr;
    QPushButton *homeButton_ = nullptr;
    QPushButton *projectsButton_ = nullptr;
    QPushButton *modelsButton_ = nullptr;
    QPushButton *settingsButton_ = nullptr;

    bool sidebarCollapsed_ = false;
};
