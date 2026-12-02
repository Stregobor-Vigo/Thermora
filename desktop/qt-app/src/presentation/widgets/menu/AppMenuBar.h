
#pragma once

#include <QMenuBar>

class AppMenuBar final : public QMenuBar
{
    Q_OBJECT

public:
    explicit AppMenuBar(QWidget *parent = nullptr);

    signals:
        void newProjectRequested();
    void openProjectRequested();
    void saveProjectRequested();
    void saveProjectAsRequested();
    void closeProjectRequested();
    void exportReportRequested();

    void undoRequested();
    void redoRequested();
    void cutRequested();
    void copyRequested();
    void pasteRequested();
    void selectAllRequested();
    void deleteRequested();

    void openHomeRequested();
    void openProjectsRequested();
    void openModelSelectionRequested();
    void openResultsRequested();
    void openSettingsRequested();
    void toggleSidebarRequested();
    void fullScreenRequested(bool enabled);

    void projectPropertiesRequested();
    void renameProjectRequested();
    void duplicateProjectRequested();
    void saveTemplateRequested();

    void chooseModelRequested();
    void componentLibraryRequested();
    void addComponentRequested();
    void validateAssemblyRequested();
    void modelingParametersRequested();

    void runCalculationRequested();
    void pauseCalculationRequested();
    void stopCalculationRequested();
    void autoRecalculationChanged(bool enabled);
    void calculationSettingsRequested();
    void calculationLogRequested();

    void minimizeWindowRequested();
    void maximizeWindowRequested();

    void userGuideRequested();
    void shortcutsRequested();
    void diagnosticsRequested();
    void aboutRequested();
    void quitRequested();
};
