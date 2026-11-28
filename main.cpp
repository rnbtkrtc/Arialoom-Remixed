#include <QtGlobal>
#ifdef Q_OS_WINDOWS
#include <windows.h>
#include <minwindef.h>
#endif

#include <QJsonArray>
#include <QJsonDocument>
#include "mainwindow.h"
#include "qjsonobject.h"
#include "qwindow.h"
#include "thirdparty/singleapplication.h"
#include <QObject>
#include <QApplication>
#include <QCoreApplication>
#include <QStandardPaths>
#include <QDebug>
#include <QDir>
#include <QRegularExpression>

void raiseWindow(QWidget &window);

/*
void customMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg) {
    QString logPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/debug.log";
    QDir().mkpath(QFileInfo(logPath).path());

    QFile file(logPath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);
        QString txt;
        switch (type) {
        case QtDebugMsg:    txt = "DEBUG: " + msg; break;
        case QtInfoMsg:     txt = "INFO: " + msg; break;
        case QtWarningMsg:  txt = "WARNING: " + msg; break;
        case QtCriticalMsg: txt = "CRITICAL: " + msg; break;
        case QtFatalMsg:    txt = "FATAL: " + msg; break;
        }
        stream << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << " - " << txt << "\n";
    }
}

*/


using namespace std;
int main(int argc, char *argv[])
{
    QString musicDir = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
    QString targetDirPath = musicDir +"/ArialoomRemixed";
    QString jsonPath = (targetDirPath+"/playlists.json");
    QDir targetDir(targetDirPath);

    if (!targetDir.mkpath("Songs") || !targetDir.mkpath("Images")) {
        qDebug() << "Failed to create directories.";
        return -1;
    }

    if (!QFile::exists(jsonPath)) {
        QFile file(jsonPath);
        if (file.open(QIODevice::WriteOnly)) {
            QJsonObject root;
            QJsonObject musicLib;
            QJsonArray playlistsArray;
            musicLib.insert("songs", QJsonArray());
            root.insert("MusicLib", musicLib);
            root.insert("playlists", playlistsArray);
            QJsonDocument doc(root);
            file.write(doc.toJson(QJsonDocument::Indented));
            file.close();
        }
    }

    //qInstallMessageHandler(customMessageHandler);


#ifdef Q_OS_WINDOWS
    SingleApplication a(argc, argv, true);

    if (a.isSecondary()) {
        AllowSetForegroundWindow( DWORD( a.primaryPid() ) );
        a.sendMessage("RAISE_WIDGET");
        return 0;
    }
#else
    SingleApplication a(argc, argv);
#endif

    MainWindow w(targetDirPath);

#ifdef Q_OS_WINDOWS
    QObject::connect(&a, &SingleApplication::receivedMessage,
                     &w, [&w] () { raiseWindow(w); } );
#else
    QObject::connect(&a, &SingleApplication::instanceStarted,
                     &w, [&w] () { raiseWindow(w); } );
#endif
    w.show();
#ifdef Q_OS_WIN

    HWND hwnd = reinterpret_cast<HWND>(w.winId());
    LONG style = GetWindowLong(hwnd, GWL_STYLE);

    SetWindowLong(hwnd, GWL_STYLE, style | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
#endif
    return a.exec();
}


void raiseWindow(QWidget &window) {
#ifdef Q_OS_WINDOWS
    HWND hwnd = (HWND)window.winId();
    if (::IsIconic(hwnd)) {
        ::ShowWindow(hwnd, SW_RESTORE);
    }
    ::SetForegroundWindow(hwnd);
#else
    window.show();
    window.raise();
    window.activateWindow();
#endif
}



