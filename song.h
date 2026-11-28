#ifndef SONG_H
#define SONG_H

#include "qcontainerfwd.h"
#include "qdatetime.h"
class Song {
public:
    Song(const QString& nameWithType);

    QString getFilePath() const;
    QString getNameWithType() const;
    QString getDisplayName() const;
    QDateTime getCreateDate() const;
    QDateTime getModifyDate() const;
    void changeName(const QString& newNameWithType);

private:
    QString path; // all three could be derived from path only but caching is faster.
    QString nameWithType;
    QString displayName;
    QDateTime createDate;
    QDateTime modifyDate;
};

#endif // SONG_H
