#ifndef GLOBALCHECKBOX_H
#define GLOBALCHECKBOX_H

#include "song.h"
#include <QCheckBox>
#include <QObject>
#include <QWidget>

class GlobalCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    GlobalCheckBox();
    GlobalCheckBox(Song*);
    Song* getSong();
    bool hitButton(const QPoint & pos) const override;

private:
    Song* song;


};

#endif // GLOBALCHECKBOX_H
