#ifndef NONSCROLLCOMBOBOX_H
#define NONSCROLLCOMBOBOX_H

#include "qcombobox.h"
#include "qevent.h"
class NonScrollComboBox : public QComboBox
{
public:
    using QComboBox::QComboBox;
protected:
    void wheelEvent(QWheelEvent *e) override;
};

#endif // NONSCROLLCOMBOBOX_H
