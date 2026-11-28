#ifndef SETTINGSINPUTHOLDER_H
#define SETTINGSINPUTHOLDER_H

#include "settingsitemholder.h"
class SettingsInputHolder : public SettingsItemHolder
{

protected:
    QString currentValue;
    QString defaultValue;
    std::function<void(const QString&)> onSignal;

public:
    SettingsInputHolder(QString title, QString info,
                        QString value, QString defaultValue,std::function<void(const QString&)> onSignal);
    virtual ~SettingsInputHolder();
    QString getValue() const override;
};

#endif // SETTINGSINPUTHOLDER_H
