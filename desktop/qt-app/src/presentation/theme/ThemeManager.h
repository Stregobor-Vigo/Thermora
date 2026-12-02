
#ifndef THERMORADESKTOP_THEMEMANAGER_H
#define THERMORADESKTOP_THEMEMANAGER_H

class ThemeManager
{
public:
    enum class Theme
    {
        Light,
        Dark
    };

    ThemeManager();

    Theme currentTheme() const;

    void applySavedTheme();
    void setTheme(Theme theme);

private:
    Theme currentTheme_ = Theme::Light;

    void applyStyleSheet();
};

#endif
