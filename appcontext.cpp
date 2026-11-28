#include "appcontext.h"
#include "qdir.h"
#include "qjsondocument.h"

AppContext& AppContext::instance(){
    static AppContext instance;
    return instance;
}

AppContext::AppContext(){
    QDir().mkpath(QFileInfo(jsonPath).absolutePath());
    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for reading:" << jsonPath;
        context = QJsonObject();
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError) {
        context = QJsonObject();
        return;
    }

    if (!doc.isObject()) {
        context = QJsonObject();
        return;
    }

    context = doc.object();
}

AppContext::~AppContext(){
    QJsonDocument doc(context);
    QFile file(jsonPath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(doc.toJson(QJsonDocument::Indented));
        file.close();
    } else {
        qWarning() << "Could not open file for writing:" << jsonPath;
    }
}

QString AppContext::getValue(QString key){
    return context.value(key).toString();
}

void AppContext::setValue(QString key, QString value){
    context.insert(key,value);
}
