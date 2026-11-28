#include <QWidget>
#include "settingsitemholder.h"
#include "qboxlayout.h"
#include "qlabel.h"
#include <QLayout>


SettingsItemHolder::SettingsItemHolder(QString title, QString info)
    : title(title),
    info(info)
{

}

SettingsItemHolder::~SettingsItemHolder()
{

}


QWidget* SettingsItemHolder::setupWidget(QLayout* layout) {
    if (mainWidget) return mainWidget;

    mainWidget = new QWidget();
    QHBoxLayout* rowLayout = new QHBoxLayout(mainWidget);

    QWidget* textContainer = new QWidget();
    textContainer->setFixedWidth(600);
    QVBoxLayout* textStack = new QVBoxLayout(textContainer);
    textStack->setContentsMargins(0, 0, 0, 0);

    textStack->addWidget(new QLabel(title));
    if(!info.isEmpty()){
        QLabel* infoLabel = new QLabel(info);
        infoLabel->setWordWrap(true);
        infoLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        infoLabel->setObjectName("settingsInfoLabel");
        textStack->addWidget(infoLabel);
    }

    rowLayout->addWidget(textContainer);
    rowLayout->addStretch(1);

    if (interactElement) {
        interactElement->setFixedWidth(interactWidth);
        interactElement->setFixedHeight(interactHeight);
        interactElement->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
        rowLayout->addWidget(interactElement, 0, Qt::AlignRight | Qt::AlignVCenter);
    }
    layout->addWidget(mainWidget);
    return mainWidget;
}
