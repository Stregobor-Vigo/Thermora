
#pragma once

#include <QMainWindow>

class QWidget;
class QPushButton;
class QResizeEvent;
class Sidebar;
class AppMenuBar;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    signals:
        void openHomeRequested();
    void openProjectsRequested();
    void openModelSelectionRequested();
    void openResultsRequested();
    void openSettingsRequested();
    void aboutRequested();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void updateResponsiveLayout();

    Sidebar *sidebar_ = nullptr;
    AppMenuBar *appMenuBar_ = nullptr;
    QPushButton *menuButton_ = nullptr;

    bool sidebarCollapsed_ = false;
};
