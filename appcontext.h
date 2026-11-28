#ifndef APPCONTEXT_H
#define APPCONTEXT_H

#include "qjsonobject.h"
#include "qstandardpaths.h"
class AppContext
{

private:
    QString jsonPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/appContext.json";
    QJsonObject context;

public:
    AppContext();
    ~AppContext();
    AppContext(const AppContext&) = delete;
    AppContext& operator=(const AppContext&) = delete;
    static AppContext& instance();

    QString getValue(QString key);
    void setValue(QString key, QString value);
};

#endif // APPCONTEXT_H
