#ifndef SETTINGS_H
#define SETTINGS_H

#include "settingssection.h"

class MainWindow;

class Settings
{

protected:
    QHash<QString,SettingsItemHolder*> settingsItems;

public:
    Settings();
    ~Settings();
    QHash<QString,SettingsItemHolder*> getSettingItems();
    SettingsItemHolder* addSettingsItem(QString key, SettingsItemHolder* newSettingsItem);
    QString getSettingsValue(QString settingsItemKey);
    void setupSettings(MainWindow* mainRef, QLayout* layout);
    void addSettingsHeader(QString text, QLayout* layout);
    QLayout* getCategoryContainer(QString text, QLayout* layout);
    void save();
};

#endif // SETTINGS_H
