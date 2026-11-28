#ifndef STRINGUTIL_H
#define STRINGUTIL_H

#include "qcontainerfwd.h"
#include "mainwindow.h"

namespace AriaStringUtil{
    QString toSettingsFormat(const QString& text);
    int getUpdateThreshold(const QString& text);
    QString getFileName(const QString& nameWithType);
    QString combineWithPath(const QString& path, const QString& nameWithType);
}

#endif // STRINGUTIL_H
