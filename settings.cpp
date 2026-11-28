#include "settings.h"
#include "appcontext.h"
#include "mainwindow.h"
#include "qlabel.h"
#include <QLayout>
#include <QSpacerItem>
#include "settingsbuttonholder.h"
#include "settingscomboboxholder.h"
#include "settingsitemholder.h"
#include "settingstoggleholder.h"
#include <QJsonObject>

Settings::Settings()
{
}


QHash<QString, SettingsItemHolder*> Settings::getSettingItems()
{
    return settingsItems;
}

Settings::~Settings()
{
    save();
    qDeleteAll(settingsItems);
}


QString Settings::getSettingsValue(QString settingsItemKey)
{
    SettingsItemHolder* item = settingsItems.value(settingsItemKey);
    if(item != nullptr){
        return item->getValue();
    }
    return QString();
}

SettingsItemHolder* Settings::addSettingsItem(QString key, SettingsItemHolder* newSettingsItem)
{
    settingsItems.insert(key,newSettingsItem);
    return newSettingsItem;
}

void Settings::save(){
    for (auto it = settingsItems.constBegin(); it != settingsItems.constEnd(); ++it) {
        QString itemName = it.key();
        SettingsItemHolder* item = it.value();

        if (item) {
            QString value = item->getValue();
            if (!value.isNull()) {
                AppContext::instance().setValue(itemName,value);
            }
        }
    }
}


void Settings::setupSettings(MainWindow* mainRef, QLayout* layout){// to do: change all with keys when I add language support
    AppContext& context = AppContext::instance();
    QLayout* categoryLayout;
    categoryLayout = getCategoryContainer("Appearance",layout);
    addSettingsItem("theme",
                    new SettingsComboBoxHolder(
                        "Application Theme",
                        "Changes the color theme in the entire application.",
                        {{"Auto","auto"},{"Light","light"}, {"Dark","dark"}},
                        context.getValue("theme"),
                        "dark", //default is set to dark instead of auto because light mode is very ugly
                        [mainRef](const QString& selected) {
                            mainRef->changeTheme(selected);
                        },
                        categoryLayout
                        ));
    addSettingsItem("border_shape",
                    new SettingsComboBoxHolder(
                        "Corner Shape",
                        "Changes the corners of the application.",
                        {{"Square","square"},{"Soft-Rounded","soft-rounded"}, {"Rounded","rounded"}, {"Circular","circle"}},
                        context.getValue("border_shape"),
                        "square",
                        [mainRef](const QString& selected) {
                            mainRef->changeBorderShape(selected);
                        },
                        categoryLayout
                        ));
    categoryLayout = getCategoryContainer("Startup Behavior",layout);
    addSettingsItem("remember_song",
                    new SettingsToggleHolder(
                        "Remember Last Song",
                        "Automatically restores the last played song on startup.",
                        context.getValue("remember_song"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));

    addSettingsItem("remember_state",
                    new SettingsToggleHolder(
                        "Remember Player State",
                        "Automatically restores volume levels, shuffle, and repeat modes on startup.",
                        context.getValue("remember_state"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));

    addSettingsItem("remember_sort",
                    new SettingsToggleHolder(
                        "Remember Sorting Mode",
                        "Automatically restores the sorting mode on startup.",
                        context.getValue("remember_sort"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));

    categoryLayout = getCategoryContainer("Installer",layout);
    addSettingsItem("download_format",
                    new SettingsComboBoxHolder(
                        "Audio Format",
                        "Determines which format the audio will be downloaded in",
                        {{"M4A", "m4a"},{"Opus", "opus"},{"MP3", "mp3"},{"FLAC", "flac"},{"WAV", "wav"}},
                        context.getValue("download_format"),
                        "m4a",
                        nullptr,
                        categoryLayout
                        ));
    addSettingsItem("embed_metadata",
                    new SettingsToggleHolder(
                        "Embed Metadata",
                        "Writes video title, channel name and details into the audio file.",
                        context.getValue("embed_metadata"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));

    addSettingsItem("embed_thumbnail",
                    new SettingsToggleHolder(
                        "Embed Thumbnail",
                        "Embeds the video thumbnail as cover art into the audio file.",
                        context.getValue("embed_thumbnail"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));
    addSettingsItem("link_behaviour",
                    new SettingsComboBoxHolder(
                        "Playlist URL Behaviour",
                        "Controls download behavior for playlist URLs. Keep in mind that individual video links often include playlist data by default. Modify this setting with caution.",
                        {{"Only Track","only_track"},{"Whole Playlist","whole_playlist"}},
                        context.getValue("link_behaviour"),
                        "only_track",
                        nullptr,
                        categoryLayout
                        ));
    addSettingsItem("update_ytdlp",
                    new SettingsComboBoxHolder(
                        "YT-DLP Auto Update Interval",
                        "Automatically updates yt-dlp to the latest version before downloading music, based on your set update interval.",
                        {{"Monthly","monthly"}, {"Weekly","weekly"},{"Daily","daily"},{"Always","always"},{"Never","never"}},
                        context.getValue("update_ytdlp"),
                        "weekly",
                        nullptr,
                        categoryLayout
                        ));
    addSettingsItem("use_system_deno",
                    new SettingsToggleHolder(
                        "Use System Deno",
                        "Uses the Deno executable found in your system's PATH instead of downloading or managing an internal version if enabled.",
                        context.getValue("use_system_deno"),
                        "true",
                        nullptr,
                        categoryLayout
                        ));
    addSettingsItem("update_deno",
                    new SettingsComboBoxHolder(
                        "Deno Auto Update Interval",
                        "Automatically updates deno to the latest version before downloading music, based on your set update interval.",
                        {{"Monthly","monthly"}, {"Weekly","weekly"},{"Daily","daily"},{"Always","always"},{"Never","never"}},
                        context.getValue("update_deno"),
                        "weekly",
                        nullptr,
                        categoryLayout
                        ));
    categoryLayout = getCategoryContainer("Miscellaneous",layout);
    addSettingsItem("sync",
                    new SettingsButtonHolder(
                        "Synchronize Music List",
                        "Refreshes the music library using the contents of the Arialoom music folder. Use this if you run into any issues or have made manual changes to the folder.",
                        "Synchronize",
                        [mainRef]() {
                            mainRef->synchronizeMusicLib();
                        },
                        categoryLayout
                        ));
    layout->addItem(new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding));
    save();
}

void Settings::addSettingsHeader(QString text, QLayout* layout){
    QLabel* header = new QLabel(text);
    header->setObjectName("settingsHeader");
    layout->addWidget(header);
}

QLayout* Settings::getCategoryContainer(QString text, QLayout* layout){
    QWidget* categoryContainer = new QWidget();
    categoryContainer->setObjectName("settingsItemBackground");
    layout->addWidget(categoryContainer);
    QLayout* categoryLayout = new QVBoxLayout(categoryContainer);
    addSettingsHeader(text,categoryLayout);
    return categoryLayout;
}



