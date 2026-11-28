#include "settingscomboboxholder.h"
#include "nonscrollcombobox.h"
#include "qcombobox.h"
#include <QAbstractItemView>

SettingsComboBoxHolder::SettingsComboBoxHolder(QString title, QString info,
                                               std::vector<std::pair<QString,QString>> availableValues,
                                               QString value, QString defaultValue,std::function<void(const QString&)> onSignal, QLayout* layout)
    : SettingsInputHolder(title, info, value, defaultValue, onSignal)
{
    interactWidth = 100;
    QComboBox* comboBox = new NonScrollComboBox();
    QWidget* container = comboBox->view()->parentWidget();
    container->setAttribute(Qt::WA_TranslucentBackground);
    container->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    container->setContentsMargins(1, 1, 1, 1);
    int targetIndex = -1;
    int defaultIndex = -1;

    for (const auto &pair : availableValues) {
        QString visibleText = pair.first;
        QString settingsValue = pair.second;
        comboBox->addItem(visibleText, settingsValue);
        if (settingsValue == value) {
            targetIndex = comboBox->count() - 1;
        }
        if (settingsValue == defaultValue) {
            defaultIndex = comboBox->count() - 1;
        }
    }

    if (targetIndex != -1) {
        comboBox->setCurrentIndex(targetIndex);
        this->currentValue = value;
    } else if (defaultIndex != -1) {
        comboBox->setCurrentIndex(defaultIndex);
        this->currentValue = defaultValue;
    } else if (comboBox->count() > 0) {
        comboBox->setCurrentIndex(0);
        this->currentValue = comboBox->currentData().toString();
    }
    this->interactElement = comboBox;
    QObject::connect(comboBox, &QComboBox::currentIndexChanged, [this, comboBox](int index){
        if (index >= 0) {
            this->currentValue = comboBox->itemData(index).toString();
            if(this->onSignal){
                this->onSignal(this->currentValue);
            }
        }
    });

    setupWidget(layout);
}

SettingsComboBoxHolder::~SettingsComboBoxHolder() {

}
