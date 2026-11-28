#ifndef PLAYLISTCARD_H
#define PLAYLISTCARD_H

#include <QFrame>
#include "playlist.h"
#include <QMenu>


namespace Ui {
class PlaylistCard; // no super class for small and big playlist button because this one can't inherit from QPushButton
}

class PlaylistCard : public QFrame
{
    Q_OBJECT

public:
    explicit PlaylistCard(Playlist *playlist,const QString&,QWidget *parent = nullptr);
    ~PlaylistCard();
    void resize(int newSize);

signals:
    void renameActionClicked();
    void deleteActionClicked();
    void setImageActionClicked();
    void mainButtonClicked();
    void deleteImageActionClicked();

private slots:
    void onSetImageActionTriggered();
    void onDeleteActionTriggered();
    void onRenameActionTriggered();
    void onCustomMenuRequested(const QPoint&);
    void onDeleteImageActionTriggered();

private:
    Ui::PlaylistCard *ui;
    QMenu *contextMenu;
    QAction *deleteAction;
    QAction *deleteImageAction;
    QAction *renameAction;
    QAction *setImageAction;
    Playlist *playlist;
};

#endif // PLAYLISTCARD_H
