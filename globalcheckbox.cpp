#include "globalcheckbox.h"

GlobalCheckBox::GlobalCheckBox() {}

GlobalCheckBox::GlobalCheckBox(Song* song){
    this->setText(song->getDisplayName());
    this->song = song;
}

Song* GlobalCheckBox::getSong(){
    return song;
}

bool GlobalCheckBox::hitButton(const QPoint & pos) const{
    Q_UNUSED(pos);
    return true;
}
