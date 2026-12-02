
#include "AppMenuBar.h"

#include <QAction>
#include <QKeySequence>
#include <QMenu>

AppMenuBar::AppMenuBar(QWidget *parent)
    : QMenuBar(parent)
{
    auto addAction = [this](
        QMenu *menu,
        const QString &text,
        const QKeySequence &shortcut,
        auto signal
    ) {
        QAction *action = menu->addAction(text);

        if (!shortcut.isEmpty()) {
            action->setShortcut(shortcut);
        }

        connect(action, &QAction::triggered, this, signal);

        return action;
    };

    auto *thermoraMenu = addMenu("Thermora");

    auto *aboutAction = addAction(
        thermoraMenu,
        "О программе Thermora",
        QKeySequence(),
        &AppMenuBar::aboutRequested
    );
    aboutAction->setMenuRole(QAction::AboutRole);

    auto *settingsAction = addAction(
        thermoraMenu,
        "Настройки",
        QKeySequence(),
        &AppMenuBar::openSettingsRequested
    );
    settingsAction->setMenuRole(QAction::PreferencesRole);

    thermoraMenu->addSeparator();

    auto *quitAction = addAction(
        thermoraMenu,
        "Завершить работу",
        QKeySequence::Quit,
        &AppMenuBar::quitRequested
    );
    quitAction->setMenuRole(QAction::QuitRole);

    auto *fileMenu = addMenu("Файл");

    addAction(
        fileMenu,
        "Новый проект",
        QKeySequence::New,
        &AppMenuBar::newProjectRequested
    );

    addAction(
        fileMenu,
        "Открыть проект...",
        QKeySequence::Open,
        &AppMenuBar::openProjectRequested
    );

    fileMenu->addSeparator();

    addAction(
        fileMenu,
        "Сохранить",
        QKeySequence::Save,
        &AppMenuBar::saveProjectRequested
    );

    addAction(
        fileMenu,
        "Сохранить как...",
        QKeySequence::SaveAs,
        &AppMenuBar::saveProjectAsRequested
    );

    fileMenu->addSeparator();

    addAction(
        fileMenu,
        "Экспортировать отчёт...",
        QKeySequence(),
        &AppMenuBar::exportReportRequested
    );

    addAction(
        fileMenu,
        "Закрыть проект",
        QKeySequence(),
        &AppMenuBar::closeProjectRequested
    );

    auto *editMenu = addMenu("Правка");

    addAction(
        editMenu,
        "Отменить",
        QKeySequence::Undo,
        &AppMenuBar::undoRequested
    );

    addAction(
        editMenu,
        "Повторить",
        QKeySequence::Redo,
        &AppMenuBar::redoRequested
    );

    editMenu->addSeparator();

    addAction(
        editMenu,
        "Вырезать",
        QKeySequence::Cut,
        &AppMenuBar::cutRequested
    );

    addAction(
        editMenu,
        "Копировать",
        QKeySequence::Copy,
        &AppMenuBar::copyRequested
    );

    addAction(
        editMenu,
        "Вставить",
        QKeySequence::Paste,
        &AppMenuBar::pasteRequested
    );

    editMenu->addSeparator();

    addAction(
        editMenu,
        "Выделить всё",
        QKeySequence::SelectAll,
        &AppMenuBar::selectAllRequested
    );

    addAction(
        editMenu,
        "Удалить",
        QKeySequence::Delete,
        &AppMenuBar::deleteRequested
    );

    auto *viewMenu = addMenu("Вид");

    addAction(
        viewMenu,
        "Главная",
        QKeySequence(),
        &AppMenuBar::openHomeRequested
    );

    addAction(
        viewMenu,
        "Мои проекты",
        QKeySequence(),
        &AppMenuBar::openProjectsRequested
    );

    addAction(
        viewMenu,
        "Выбор модели",
        QKeySequence(),
        &AppMenuBar::openModelSelectionRequested
    );

    addAction(
        viewMenu,
        "Результаты",
        QKeySequence(),
        &AppMenuBar::openResultsRequested
    );

    viewMenu->addSeparator();

    addAction(
        viewMenu,
        "Настройки",
        QKeySequence(),
        &AppMenuBar::openSettingsRequested
    );

    addAction(
        viewMenu,
        "Показать/скрыть боковую панель",
        QKeySequence(),
        &AppMenuBar::toggleSidebarRequested
    );

    auto *fullScreenAction = viewMenu->addAction("Полноэкранный режим");
    fullScreenAction->setCheckable(true);

    connect(
        fullScreenAction,
        &QAction::toggled,
        this,
        &AppMenuBar::fullScreenRequested
    );

    auto *projectMenu = addMenu("Проект");

    addAction(
        projectMenu,
        "Свойства проекта",
        QKeySequence(),
        &AppMenuBar::projectPropertiesRequested
    );

    addAction(
        projectMenu,
        "Переименовать проект",
        QKeySequence(),
        &AppMenuBar::renameProjectRequested
    );

    addAction(
        projectMenu,
        "Дублировать проект",
        QKeySequence(),
        &AppMenuBar::duplicateProjectRequested
    );

    addAction(
        projectMenu,
        "Сохранить как шаблон",
        QKeySequence(),
        &AppMenuBar::saveTemplateRequested
    );

    auto *modelingMenu = addMenu("Моделирование");

    addAction(
        modelingMenu,
        "Выбрать модель",
        QKeySequence(),
        &AppMenuBar::chooseModelRequested
    );

    addAction(
        modelingMenu,
        "Библиотека компонентов",
        QKeySequence(),
        &AppMenuBar::componentLibraryRequested
    );

    addAction(
        modelingMenu,
        "Добавить компонент",
        QKeySequence(),
        &AppMenuBar::addComponentRequested
    );

    modelingMenu->addSeparator();

    addAction(
        modelingMenu,
        "Проверить конструкцию",
        QKeySequence(),
        &AppMenuBar::validateAssemblyRequested
    );

    addAction(
        modelingMenu,
        "Параметры моделирования",
        QKeySequence(),
        &AppMenuBar::modelingParametersRequested
    );

    auto *calculationMenu = addMenu("Расчёт");

    addAction(
        calculationMenu,
        "Запустить расчёт",
        QKeySequence(),
        &AppMenuBar::runCalculationRequested
    );

    addAction(
        calculationMenu,
        "Приостановить расчёт",
        QKeySequence(),
        &AppMenuBar::pauseCalculationRequested
    );

    addAction(
        calculationMenu,
        "Остановить расчёт",
        QKeySequence(),
        &AppMenuBar::stopCalculationRequested
    );

    calculationMenu->addSeparator();

    auto *autoRecalculationAction =
        calculationMenu->addAction("Автоматический пересчёт");

    autoRecalculationAction->setCheckable(true);
    autoRecalculationAction->setChecked(true);

    connect(
        autoRecalculationAction,
        &QAction::toggled,
        this,
        &AppMenuBar::autoRecalculationChanged
    );

    addAction(
        calculationMenu,
        "Настройки расчёта",
        QKeySequence(),
        &AppMenuBar::calculationSettingsRequested
    );

    addAction(
        calculationMenu,
        "Журнал расчётов",
        QKeySequence(),
        &AppMenuBar::calculationLogRequested
    );

    auto *windowMenu = addMenu("Окно");

    addAction(
        windowMenu,
        "Свернуть",
        QKeySequence(),
        &AppMenuBar::minimizeWindowRequested
    );

    addAction(
        windowMenu,
        "Развернуть",
        QKeySequence(),
        &AppMenuBar::maximizeWindowRequested
    );

    auto *helpMenu = addMenu("Справка");

    addAction(
        helpMenu,
        "Руководство пользователя",
        QKeySequence(),
        &AppMenuBar::userGuideRequested
    );

    addAction(
        helpMenu,
        "Горячие клавиши",
        QKeySequence(),
        &AppMenuBar::shortcutsRequested
    );

    addAction(
        helpMenu,
        "Диагностика системы",
        QKeySequence(),
        &AppMenuBar::diagnosticsRequested
    );
}
