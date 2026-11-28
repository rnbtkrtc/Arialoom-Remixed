#include "settingssection.h"


SettingsSection::SettingsSection(QString title, QHash<QString,SettingsItemHolder*> settingsItems)
    : title(title),settingsItems(settingsItems)
{

}



SettingsSection::~SettingsSection()
{
    qDeleteAll(settingsItems);
}


QHash<QString,SettingsItemHolder*> SettingsSection::getSettingsItems(){
    return settingsItems;
}

QString SettingsSection::getSettingsValue(QString settingItemKey)
{
    SettingsItemHolder* item = settingsItems.value(settingItemKey);
    if(item != nullptr){
        return item->getValue();
    }
    return QString();
}

SettingsItemHolder* SettingsSection::addItem(QString key, SettingsItemHolder* newItem)
{
    settingsItems.insert(key,newItem);
    return newItem;
}
