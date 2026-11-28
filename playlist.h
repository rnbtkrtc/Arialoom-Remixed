#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <QString>
#include <QFile>
#include <QDir>
#include <vector>
#include "song.h"

class Playlist
{
public:
    Playlist();
    Playlist(const QString& name);
    Playlist(const QString& name, const std::vector<Song*>& songs);
    void addToList(Song* song);
    const QString& getName() const;
    void setName(const QString& name);
    QString getImageLocation();
    static QString getImageLocationForPlaylist(const QString& playlistName);
    void setImage(QFile imageLocation);
    void deleteImage();
    bool hasImage();
    std::vector<Song *> getList();
    void setList(std::vector<Song*> newList);
    void replaceListElement(int index, Song* song);
    void deleteListElement(int index);
    void clearList();

private:
    std::vector<Song*> playOrderPlaylist;
    QString name;
};

#endif // PLAYLIST_H
