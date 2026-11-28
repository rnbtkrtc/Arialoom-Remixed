#ifndef SETTINGSITEMHOLDER_H
#define SETTINGSITEMHOLDER_H


#include <QWidget>
class SettingsItemHolder
{

protected:
    QWidget* mainWidget = nullptr;
    QString title;
    QString info;
    int interactHeight = 30;
    int interactWidth = 120;
    QWidget* interactElement;


public:
    SettingsItemHolder(QString title, QString info);
    virtual ~SettingsItemHolder();
    QWidget* setupWidget(QLayout* layout);
    virtual QString getValue() const = 0;
};


#endif // SETTINGSITEMHOLDER_H
