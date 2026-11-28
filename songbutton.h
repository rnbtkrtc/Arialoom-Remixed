#ifndef SONGBUTTON_H
#define SONGBUTTON_H

#include <QPushButton>
#include <QMenu>
#include <QAction>
#include <QFileInfo>
#include <QDateTime>
#include <vector>
#include "playlist.h"

using namespace std;
class SongButton : public QPushButton
{
    Q_OBJECT

public:
    enum Mode{
        LibraryMode,
        PlaylistMode
    };

    SongButton(Song*, Mode mode, QWidget *parent = nullptr);
    ~SongButton();

    void renameDeleteEnableDisable(bool);
    void connectCustomRequest();
    void addToPlaylistPrep(const vector<Playlist*>&);
    Song* getSong();

signals:
    void renameActionClicked();
    void deleteActionClicked();
    void removeFromPlaylistActionClicked();

private slots:
    void onRenameActionTriggered();
    void onDeleteActionTriggered();
    void onRemoveFromPlaylistActionTriggered();
    void onCustomMenuRequested(const QPoint&);

private:
    Mode mode;
    Song* song;

    QMenu* contextMenu;
    QAction *renameAction;
    QAction *deleteAction;
    QMenu *addToPlaylistMenu;
    vector<QAction*> addToPlaylistActions;

    QAction *removeFromPlaylistAction;
};

#endif // SONGBUTTON_H
