#ifndef PLAYLISTSMALLBUTTON_H
#define PLAYLISTSMALLBUTTON_H

#include <QObject>
#include <QPushButton>
#include <QMenu>
#include "playlist.h"

using namespace std;

class PlaylistSmallButton : public QPushButton
{
    Q_OBJECT

signals:
    void renameActionClicked();
    void deleteActionClicked();

public:
    PlaylistSmallButton(Playlist *playlist = nullptr,QWidget *parent = nullptr);

private slots:
    void onRenameActionTriggered();
    void onDeleteActionTriggered();
    void onCustomMenuRequested(const QPoint&);

private:
    QMenu *contextMenu;
    QAction *renameAction;
    QAction *deleteAction;
    Playlist *playlist;

};

#endif // PLAYLISTSMALLBUTTON_H
