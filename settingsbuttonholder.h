#ifndef SETTINGSBUTTONHOLDER_H
#define SETTINGSBUTTONHOLDER_H

#include "settingsitemholder.h"
class SettingsButtonHolder : public SettingsItemHolder
{

protected:
    std::function<void(void)> onSignal;

public:
    SettingsButtonHolder(QString title, QString info, QString buttonText, std::function<void(void)> onSignal, QLayout* layout);
    ~SettingsButtonHolder();
    QString getValue() const override;
};


#endif // SETTINGSBUTTONHOLDER_H
