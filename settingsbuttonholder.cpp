#include "settingsbuttonholder.h"
#include "qpushbutton.h"

SettingsButtonHolder::SettingsButtonHolder(QString title, QString info, QString buttonText, std::function<void(void)> onSignal, QLayout *layout)
    : SettingsItemHolder(title, info),onSignal(onSignal)
{
    QPushButton* btn = new QPushButton(buttonText);

    this->interactElement = btn;

    QObject::connect(btn, &QPushButton::clicked, [this](){
        if (this->onSignal) {
            this->onSignal();
        }
    });
    setupWidget(layout);
}

SettingsButtonHolder::~SettingsButtonHolder() {

}

QString SettingsButtonHolder::getValue() const {
    return nullptr;
}
