#include "stringUtil.h"
#include "qdir.h"
#include "mainwindow.h"
#include <QString>

using namespace std;

QString AriaStringUtil::toSettingsFormat(const QString& text){
    QString output = text.toLower().replace(" ", "_");
    return output;
}

int AriaStringUtil::getUpdateThreshold(const QString &text) {
    QString choice = text.toLower();
    if (choice == "always")  return 0;
    if (choice == "daily")   return 1;
    if (choice == "weekly")  return 7;
    if (choice == "monthly") return 30;
    return -1;
}

QString AriaStringUtil::getFileName(const QString& nameWithType){
    return nameWithType.section('.', 0, -2);
}

QString AriaStringUtil::combineWithPath(const QString& path, const QString& nameWithType){
    QDir directory(path);
    return directory.filePath(nameWithType);
}
