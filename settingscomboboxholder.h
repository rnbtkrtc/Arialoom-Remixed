#ifndef SETTINGSCOMBOBOXHOLDER_H
#define SETTINGSCOMBOBOXHOLDER_H

#include "settingsinputholder.h"
class SettingsComboBoxHolder : public SettingsInputHolder
{

public:
    SettingsComboBoxHolder(QString title, QString info,
                            std::vector<std::pair<QString,QString>> availableValues,
                           QString value, QString defaultValue,std::function<void(const QString&)> onSignal, QLayout* layout);
    ~SettingsComboBoxHolder();

};


#endif // SETTINGSCOMBOBOXHOLDER_H
