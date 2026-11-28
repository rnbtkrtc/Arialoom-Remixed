#include "playlist.h"
#include "mainwindow.h"
#include "stringUtil.h"
#include <QDir>
#include <QFileDialog>

Playlist::Playlist(){
}

Playlist::Playlist(const QString& str) : name(str){
}

Playlist::Playlist(const QString& str, const std::vector<Song*>& vec) : playOrderPlaylist(vec), name(str){
}

void Playlist::addToList(Song* song){
    playOrderPlaylist.push_back(song);
}

std::vector<Song*> Playlist::getList(){
    return playOrderPlaylist;
}

void Playlist::setList(std::vector<Song*> newList){
    playOrderPlaylist = newList;
}

const QString& Playlist::getName() const{
    return name;
}

void Playlist::setName(const QString& str){
    name = str;
}

void Playlist::replaceListElement(int index, Song* song){
    playOrderPlaylist.at(index) = song;
}

void Playlist::deleteListElement(int index){
    playOrderPlaylist.erase(playOrderPlaylist.begin() + index);
}

void Playlist::clearList(){
    playOrderPlaylist.clear();
}

QString Playlist::getImageLocation(){
    return getImageLocationForPlaylist(name);
}

void Playlist::setImage(QFile userImageSource){
    QDir imageDir(MainWindow::imagePath);
    if(!imageDir.exists()){
        if(!QDir().mkpath(MainWindow::imagePath)){
            qDebug() << "Failed to create image directory!";
            return;
        }
    }

    QFile userImageDestination(MainWindow::imagePath + "/" + name + ".png");
    if(userImageSource.exists()){
        if(userImageSource.open(QIODevice::ReadOnly) && userImageDestination.open(QIODevice::WriteOnly)){
            QByteArray buffer;
            while(!userImageSource.atEnd()){
                buffer = userImageSource.read(8192);
                userImageDestination.write(buffer);
            }
            userImageSource.close();
            userImageDestination.close();
        }
    }
}

void Playlist::deleteImage(){
    QDir imageDir(MainWindow::imagePath);
    if(!imageDir.exists()){
        return;
    }

    QFile userImage(MainWindow::imagePath + "/" + name + ".png");
    userImage.remove();
}

bool Playlist::hasImage(){
    QDir imageDir(MainWindow::imagePath);
    if(imageDir.exists() && QFile::exists(MainWindow::imagePath + "/" + name + ".png")){
        return true;
    }
    return false;
}

QString Playlist::getImageLocationForPlaylist(const QString& playlistName){
    return AriaStringUtil::combineWithPath(MainWindow::imagePath, playlistName) + ".png";
}
