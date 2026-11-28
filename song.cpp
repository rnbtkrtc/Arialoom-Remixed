#include "song.h"
#include "mainwindow.h"
#include <QFileInfo>
#include <QDir>

Song::Song(const QString& nameWithType)
    : nameWithType(nameWithType)
{
    path = QDir(MainWindow::songPath).filePath(nameWithType);
    QFileInfo fileInfo(path);
    createDate = fileInfo.birthTime();
    modifyDate = fileInfo.lastModified();
    displayName = fileInfo.completeBaseName();
}

QString Song::getFilePath() const{
    return path;
}

QString Song::getNameWithType() const{
    return nameWithType;
}

QString Song::getDisplayName() const{
    return displayName;
}

QDateTime Song::getCreateDate() const{
    return createDate;
}

QDateTime Song::getModifyDate() const{
    return modifyDate;
}


void Song::changeName(const QString& newNameWithType){
    nameWithType = newNameWithType;
    path = QDir(MainWindow::songPath).filePath(nameWithType);

    QFileInfo fileInfo(path);
    createDate = fileInfo.birthTime();
    modifyDate = fileInfo.lastModified();
    displayName = fileInfo.completeBaseName();
}
