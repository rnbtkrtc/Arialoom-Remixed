#ifndef SETTINGSTOGGLEHOLDER_H
#define SETTINGSTOGGLEHOLDER_H

#include "settingsinputholder.h"
class SettingsToggleHolder : public SettingsInputHolder
{

public:
    SettingsToggleHolder(QString title, QString info,
                           QString value, QString defaultValue, std::function<void(const QString&)> onSignal, QLayout* layout);
    ~SettingsToggleHolder();

};

#endif // SETTINGSTOGGLEHOLDER_H
