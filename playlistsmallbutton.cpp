#include "playlistsmallbutton.h"

PlaylistSmallButton::PlaylistSmallButton(Playlist *playlist,QWidget *parent)
    : QPushButton{parent},playlist(playlist)
{
    contextMenu = new QMenu(this);
    renameAction = new QAction("Rename Playlist", this);
    connect(renameAction, &QAction::triggered, this, &PlaylistSmallButton::onRenameActionTriggered);
    contextMenu->addAction(renameAction);
    deleteAction = new QAction("Delete Playlist", this);
    connect(deleteAction, &QAction::triggered, this, &PlaylistSmallButton::onDeleteActionTriggered);
    contextMenu->addAction(deleteAction);
    this->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this,&PlaylistSmallButton::customContextMenuRequested,this,&PlaylistSmallButton::onCustomMenuRequested);
}

void PlaylistSmallButton::onCustomMenuRequested(const QPoint& pos){
    contextMenu->exec(mapToGlobal(pos));
}

void PlaylistSmallButton::onRenameActionTriggered() {
    emit renameActionClicked();
}

void PlaylistSmallButton::onDeleteActionTriggered() {
    emit deleteActionClicked();
}

