
#include "ThemeManager.h"

#include <QApplication>
#include <QFile>
#include <QSettings>
#include <QDebug>

ThemeManager::ThemeManager() = default;

ThemeManager::Theme ThemeManager::currentTheme() const
{
    return currentTheme_;
}

void ThemeManager::applySavedTheme()
{
    QSettings settings;

    const QString savedTheme =
        settings.value("appearance/theme", "light").toString();

    if (savedTheme == "dark") {
        currentTheme_ = Theme::Dark;
    } else {
        currentTheme_ = Theme::Light;
    }

    applyStyleSheet();
}

void ThemeManager::setTheme(Theme theme)
{
    if (currentTheme_ == theme) {
        return;
    }

    currentTheme_ = theme;

    QSettings settings;

    settings.setValue(
        "appearance/theme",
        currentTheme_ == Theme::Dark ? "dark" : "light"
    );

    settings.sync();

    applyStyleSheet();
}

void ThemeManager::applyStyleSheet()
{
    const QString resourcePath =
        currentTheme_ == Theme::Dark
            ? ":/themes/dark.qss"
            : ":/themes/light.qss";

    QFile file(resourcePath);

    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Could not load theme:" << resourcePath;
        return;
    }

    const QString styleSheet =
        QString::fromUtf8(file.readAll());

    QApplication *application =
        qobject_cast<QApplication *>(QApplication::instance());

    if (application) {
        application->setStyleSheet(styleSheet);
    }
}
