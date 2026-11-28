#include "settingsinputholder.h"


SettingsInputHolder::SettingsInputHolder(QString title, QString info,
                                         QString value, QString defaultValue,std::function<void(const QString&)> onSignal)
    : SettingsItemHolder(title, info),
    currentValue(value),defaultValue(defaultValue),onSignal(onSignal)
{
    interactWidth = 20;
    interactHeight = 20;
}

SettingsInputHolder::~SettingsInputHolder()
{
}

QString SettingsInputHolder::getValue() const
{
    if(currentValue.isEmpty()){
        return nullptr;
    }
    return currentValue;
}
