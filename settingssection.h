#ifndef SETTINGSSECTION_H
#define SETTINGSSECTION_H


#include <QString>
#include "settingsitemholder.h"

class SettingsSection
{

protected:
    QString title;
    QHash<QString,SettingsItemHolder*> settingsItems;
public:
    SettingsSection(QString title, QHash<QString,SettingsItemHolder*> settingsItems);
    ~SettingsSection();
    SettingsItemHolder* addItem(QString key, SettingsItemHolder* newItem);
    QHash<QString,SettingsItemHolder*> getSettingsItems();
    QString getSettingsValue(QString settingItemKey);
};

#endif // SETTINGSSECTION_H
