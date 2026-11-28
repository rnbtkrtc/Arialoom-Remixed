#include "songbutton.h"
#include "stringUtil.h"
#include "mainwindow.h"

SongButton::SongButton(Song* song, Mode mode, QWidget *parent)
    : QPushButton(parent), mode(mode), song(song)
{
    contextMenu = new QMenu(this);

    if(mode == LibraryMode){
        renameAction = new QAction("Rename Track", this);
        connect(renameAction, &QAction::triggered, this, &SongButton::onRenameActionTriggered);
        contextMenu->addAction(renameAction);

        deleteAction = new QAction("Delete Track", this);
        connect(deleteAction, &QAction::triggered, this, &SongButton::onDeleteActionTriggered);
        contextMenu->addAction(deleteAction);

        addToPlaylistMenu = new QMenu("Add to Playlist", this);
        contextMenu->addMenu(addToPlaylistMenu);
    }else{
        renameAction = nullptr;
        deleteAction = nullptr;
        addToPlaylistMenu = nullptr;

        removeFromPlaylistAction = new QAction("Remove from Playlist", this);
        connect(removeFromPlaylistAction, &QAction::triggered, this, &SongButton::onRemoveFromPlaylistActionTriggered);
        contextMenu->addAction(removeFromPlaylistAction);
        connectCustomRequest();
    }

    this->setContextMenuPolicy(Qt::CustomContextMenu);
}

SongButton::~SongButton(){
    if(mode == LibraryMode){
        delete renameAction;
        delete deleteAction;
        for(QAction* action : addToPlaylistActions){
            delete action;
        }
        delete addToPlaylistMenu;
    }else{
        delete removeFromPlaylistAction;
    }
    delete contextMenu;
}

void SongButton::onRenameActionTriggered(){
    emit renameActionClicked();
}

void SongButton::onDeleteActionTriggered(){
    emit deleteActionClicked();
}

void SongButton::onRemoveFromPlaylistActionTriggered(){
    emit removeFromPlaylistActionClicked();
}

void SongButton::onCustomMenuRequested(const QPoint& pos){
    contextMenu->exec(mapToGlobal(pos));
}

void SongButton::renameDeleteEnableDisable(bool input){
    if(mode == LibraryMode){
        renameAction->setEnabled(input);
        deleteAction->setEnabled(input);
    }
}

Song* SongButton::getSong(){
    return song;
}

void SongButton::connectCustomRequest(){
    connect(this,&SongButton::customContextMenuRequested,this,&SongButton::onCustomMenuRequested);
}

void SongButton::addToPlaylistPrep(const vector<Playlist*>& vec){
    if(mode != LibraryMode) return;

    for(QAction* action : addToPlaylistActions){
        delete action;
    }
    addToPlaylistActions.clear();

    for(size_t i = 1; i < vec.size(); i++){ //starting from 1 because vec.at(0) is MusicLib
        addToPlaylistActions.push_back(new QAction(vec.at(i)->getName(),this));
        addToPlaylistMenu->addAction(addToPlaylistActions.back());
        connect(addToPlaylistActions.back(),&QAction::triggered,this,[=](){
            vec.at(i)->addToList(song);
        });
    }
}
