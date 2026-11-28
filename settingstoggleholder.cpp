#include "settingstoggleholder.h"
#include "qcheckbox.h"

SettingsToggleHolder::SettingsToggleHolder(QString title, QString info,
                                           QString value, QString defaultValue,std::function<void(const QString&)> onSignal, QLayout* layout)
    : SettingsInputHolder(title, info, value, defaultValue, onSignal)
{
    interactHeight = 25;
    interactWidth = 25;
    QCheckBox* checkBox = new QCheckBox();

    QString checkValue = value.toLower();
    if (checkValue.isEmpty()) {
        checkValue = defaultValue.toLower();
    }

    bool isChecked = (checkValue == "true" || checkValue == "1");
    checkBox->setChecked(isChecked);

    this->currentValue = isChecked ? "true" : "false";
    this->interactElement = checkBox;

    QObject::connect(checkBox, &QCheckBox::toggled, [this](bool checked){
        QString strVal = checked ? "true" : "false";
        this->currentValue = strVal;
        if (this->onSignal){
            this->onSignal(strVal);
        }
    });
    setupWidget(layout);
}

SettingsToggleHolder::~SettingsToggleHolder() {

}
