QT       += core gui multimedia network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    appcontext.cpp \
    customtitlebar.cpp \
    deletedialog.cpp \
    globalcheckbox.cpp \
    main.cpp \
    mainwindow.cpp \
    musicengine.cpp \
    nonscrollcombobox.cpp \
    playlist.cpp \
    playlistcard.cpp \
    playlistsmallbutton.cpp \
    renamedialog.cpp \
    resizedetector.cpp \
    settings.cpp \
    settingsbuttonholder.cpp \
    settingscomboboxholder.cpp \
    settingsinputholder.cpp \
    settingsitemholder.cpp \
    settingstoggleholder.cpp \
    song.cpp \
    songbutton.cpp \
    stringUtil.cpp \
    thirdparty/singleapplication.cpp \
    thirdparty/singleapplication_p.cpp

HEADERS += \
    appcontext.h \
    customtitlebar.h \
    deletedialog.h \
    globalcheckbox.h \
    mainwindow.h \
    musicengine.h \
    nonscrollcombobox.h \
    playlist.h \
    playlistcard.h \
    playlistsmallbutton.h \
    renamedialog.h \
    resizedetector.h \
    settings.h \
    settingsbuttonholder.h \
    settingscomboboxholder.h \
    settingsinputholder.h \
    settingsitemholder.h \
    settingstoggleholder.h \
    song.h \
    songbutton.h \
    stringUtil.h \
    thirdparty/singleapplication.h \
    thirdparty/singleapplication_p.h

FORMS += \
    deletedialog.ui \
    mainwindow.ui \
    playlistcard.ui \
    renamedialog.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
