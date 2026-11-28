#include "mainwindow.h"
#include "appcontext.h"
#include "qjsonarray.h"
#include "qjsonobject.h"
#include "qstandardpaths.h"
#include "qwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>
#include <QWidget>
#include <QDir>
#include <QClipboard>
#include <QPainter>
#include <QStandardItemModel>
#include <QFileDialog>
#include <QStyleHints>
#include "playlistcard.h"
#include "playlistsmallbutton.h"
#include "songbutton.h"
#include "renamedialog.h"
#include "deletedialog.h"
#include "globalcheckbox.h"
#include <cstdlib>
#include <cstdio>
#include <time.h>
#include <QProcess>
#include "resizedetector.h"
#include <QFont>
#include <QMouseEvent>
#include <QJsonDocument>
#include <QCursor>
#include <QStyle>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "stringUtil.h"
#include <QMetaEnum>
#include <QScrollBar>
#include <QtGlobal>

using namespace std;

QString MainWindow::playlistJsonPath;
QString MainWindow::songPath;
QString MainWindow::imagePath;

QString MainWindow::ytdlpPath;
QString MainWindow::denoPath;

string toLower(const string& str){
    string newStr = str;
    for(size_t i = 0; i < str.length() ; i++){
        newStr.at(i) = tolower(static_cast<unsigned char>(str.at(i)));
    }
    return newStr;
}

int checkFileNameLegality(const QString& fileName){ // 0-correct|1-empty|2-starts with blank characters|3-has illegal characters
    if (fileName.isEmpty()) return 1;
    if (fileName.startsWith(' ')) return 2;

#ifdef Q_OS_WIN
    static const QString illegalChars = "<>:\"/\\|?*";
#else
    static const QString illegalChars = "/";
#endif

    for(QChar c : fileName){
        if (illegalChars.contains(c)) return 3;
    }

    return 0;
};


MainWindow::MainWindow(const QString& path,QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{

#ifdef Q_OS_WIN
    ytdlpPath =  QDir(binFolder()).filePath("yt-dlp.exe");
    denoPath =  QDir(binFolder()).filePath("deno.exe");;
#else
    ytdlpPath =  QDir(binFolder()).filePath("yt-dlp");
    denoPath =  QDir(binFolder()).filePath("deno");;
#endif
    playlistJsonPath = path + "/playlists.json";
    songPath = path + "/Songs";
    imagePath = path + "/Images";
    ui->setupUi(this);
    originalStyle = styleSheet();
    ui->playlistScroll->setVisible(false);
    ui->settingsTab->setVisible(false);
    ui->copyErrorButton->setVisible(false);
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    settings.setupSettings(this,ui->settingsScrollContent->layout());
    changeTheme(AppContext::instance().getValue("theme"));
    changeBorderShape(AppContext::instance().getValue("border_shape"));
    ui->closeButton->installEventFilter(this);
    ui->maxButton->installEventFilter(this);
    ui->minimizeButton->installEventFilter(this);

    timeTooltipLabel = new QLabel(this);
    timeTooltipLabel->setObjectName("timeTooltip");
    timeTooltipLabel->hide();

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [&](){
        resizeMouseCond = resizeCorrectLocations(mapFromGlobal(QCursor::pos()));
        if(resizeMouseCond != 0){
            ui->customTitle->setEnabled(false);
        }
        else{
            ui->customTitle->setEnabled(true);
        }
        });
    timer->start(100);

    QFile file(playlistJsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Playlists were not loaded correctly";
    } else {
        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonObject root = doc.object();

        QJsonObject musicLib = root["MusicLib"].toObject();
        QJsonArray allSongs = musicLib["songs"].toArray();

        Playlist *musicLibPlaylist = new Playlist("MusicLib");
        playlists.push_back(musicLibPlaylist);
        for (const QJsonValue &value : as_const(allSongs)) {
            QString songName = value.toString();
            Song* newSong = new Song(songName);
            songHash.insert(songName,newSong);
            musicLibPlaylist->addToList(newSong);
        }

        QJsonArray playlistsArray = root["playlists"].toArray();
        for (const QJsonValue &pVal : as_const(playlistsArray)) {
            QJsonObject pObj = pVal.toObject();
            QString name = pObj["name"].toString();

            if (!name.isEmpty()) {
                Playlist* newPlaylist = new Playlist(name);
                QJsonArray pSongs = pObj["songs"].toArray();
                for (const QJsonValue &sVal : as_const(pSongs)) {
                    auto it = songHash.constFind(sVal.toString());
                    if (it != songHash.constEnd()){
                        newPlaylist->addToList(*it);
                    }
                }
                playlists.push_back(newPlaylist);
            }
        }
    }

    restoreValuesAtStart();


    connect(engine.getPlayer(), &QMediaPlayer::mediaStatusChanged, this, [&](QMediaPlayer::MediaStatus status){
    if (status == QMediaPlayer::EndOfMedia) {
        onSongEnded();
        lastUpdateTime = -100;
    }
    });

    connect(engine.getPlayer(),&QMediaPlayer::positionChanged,this,[&](qint64 position){
        if(position - lastUpdateTime >= requiredUpdateTime){
            if(sliderHoldFlag == 0){
                ui->songSlider->setSliderPosition(position);
            }
            QString currentText;
            QString seconds = QString::number((position%60000)/1000);
            QString minutes = QString::number((position%3600000)/60000);
            QString hours = QString::number(position/3600000);
            if(seconds.length()==1){
                seconds = "0"+seconds;
            }
            if(minutes.length()==1){
                minutes = "0"+minutes;
            }
            if(QString::number(ui->songSlider->maximum()/3600000)!="0"){
                currentText = hours + ":" + minutes + ":" + seconds;
            }
            else{
                currentText = minutes + ":" + seconds;
            }
            ui->currentTimeLabel->setText(currentText);
            lastUpdateTime = position;
        }
    });
    connect(engine.getPlayer(),&QMediaPlayer::mediaStatusChanged,this, [=](QMediaPlayer::MediaStatus status){
        if (status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia) {
            int duration = engine.getPlayer()->duration();
            ui->songSlider->setRange(0,duration);
            QString durationText;
            QString seconds = QString::number((duration%60000)/1000);
            QString minutes = QString::number((duration%3600000)/60000);
            QString hours = QString::number(duration/3600000);
            QString name = engine.getCurrentSongName();
            ui->songNameLabelBottom->setText(name);
            if(engine.getCurrentPlaylist()->getName() == "MusicLib"){
                ui->playlistNameLabelBottom->setVisible(false);
            }
            else{
                ui->playlistNameLabelBottom->setVisible(true);
                ui->playlistNameLabelBottom->setText(engine.getCurrentPlaylist()->getName());
            }
            if(seconds.length()==1){
                seconds = "0"+seconds;
            }
            if(minutes.length()==1){
                minutes = "0"+minutes;
            }
            if(hours!="0"){
                durationText = hours + ":" + minutes + ":" + seconds;
                ui->currentTimeLabel->setText("0:00:00");
            }
            else{
                durationText = minutes + ":" + seconds;
                ui->currentTimeLabel->setText("00:00");
            }
            ui->DurationLabel->setText(durationText);
            lastUpdateTime = -100;
        }
    });

    connect(ui->songSlider,&QSlider::sliderPressed,this,[this](){
        sliderHoldFlag = 1;
        updateTooltipPosition(ui->songSlider->value());
        timeTooltipLabel->show();
    });

    connect(ui->songSlider,&QSlider::sliderMoved,this,[this](int position){
        if(sliderHoldFlag){
            updateTooltipPosition(position);
        }
    });


    connect(ui->audioSlider,&QSlider::sliderMoved,this,[this](){
        engine.setAndUpdateVolume(ui->audioSlider->value());
    });

    connect(ui->audioSlider,&QSlider::sliderReleased,this,[this](){
        engine.setAndUpdateVolume(ui->audioSlider->value());
        AppContext::instance().setValue("audio",QString::number(ui->audioSlider->value()));
    });

    connect(ui->songSlider,&QSlider::sliderReleased,this,[this](){
        int position = ui->songSlider->value();
        if(engine.getPlayer()->playbackState() == QMediaPlayer::StoppedState){
            engine.getPlayer()->play();
        }
        engine.getPlayer()->setPosition(position);
        lastUpdateTime = -100;
        sliderHoldFlag = 0;
        timeTooltipLabel->hide();

    });
    ResizeDetector *filter = new ResizeDetector(this);
    ui->playlistCardWrap->installEventFilter(filter);
    ui->playlistScroll->installEventFilter(filter);
    connect(filter, &ResizeDetector::resizing, this, [=](){
        setPlaylistCardSizes();
    });
    connect(filter,&ResizeDetector::resizingStopped,this,[=](){
        if(ui->playlistScroll->isVisible()){
            clearPlaylistButtonsVertical();
            loadScrollPlaylistButtons();
        }
    });

    ui->playlistCardGrid->setViewMode(QListView::IconMode);
    ui->playlistCardGrid->setResizeMode(QListView::Adjust);
    ui->playlistCardGrid->setMovement(QListView::Static);
    ui->playlistCardGrid->setWordWrap(true);
    ui->playlistCardGrid->setWrapping(true);
    ui->playlistCardGrid->setSpacing(15);
    ui->playlistCardGrid->setUniformItemSizes(false);
    ui->playlistCardGrid->setEditTriggers(QListView::NoEditTriggers);
    ui->playlistCardGrid->setItemAlignment(Qt::AlignCenter);

    connect(ui->playlistGridSearchLine,&QLineEdit::textChanged,this,[=](const QString &text) {
        for (int i = 0; i < playlistCardSourceModel->rowCount(); ++i) {
            QString playlistName = playlistCardSourceModel->item(i)->text();
            bool matches = playlistName.contains(text, Qt::CaseInsensitive);
            ui->playlistCardGrid->setRowHidden(i, !matches);
        }
    });

    connect(ui->importButton,&QPushButton::clicked,this,&MainWindow::onImportButtonClicked);
    connect(ui->minimizeButton,&QPushButton::clicked,this,&MainWindow::onMinimizeButtonClicked);
    connect(ui->maxButton,&QPushButton::clicked,this,&MainWindow::onMaxButtonClicked);
    connect(ui->closeButton,&QPushButton::clicked,this,&MainWindow::onCloseButtonClicked);
    connect(ui->musicLibButton,&QPushButton::clicked,this,&MainWindow::onMusicLibButtonClicked);
    connect(ui->playButton,&QPushButton::clicked,this,&MainWindow::onPlayButtonClicked);
    connect(ui->nextButton,&QPushButton::clicked,this,&MainWindow::onNextButtonClicked);
    connect(ui->previousButton,&QPushButton::clicked,this,&MainWindow::onPreviousButtonClicked);
    connect(ui->mixButton,&QPushButton::clicked,this,&MainWindow::onMixButtonClicked);
    connect(ui->repeatButton,&QPushButton::clicked,this,&MainWindow::onRepeatButtonClicked);
    connect(ui->playlistScrollButton,&QPushButton::clicked,this,&MainWindow::onPlaylistScrollButtonClicked);
    connect(ui->playlistGridButton,&QPushButton::clicked,this,&MainWindow::onPlaylistGridButtonClicked);
    connect(ui->createPlaylistMenuButton,&QPushButton::clicked,this,&MainWindow::onPlaylistCreateMenuButtonClicked);
    connect(ui->createPlaylistButton,&QPushButton::clicked,this,&MainWindow::onCreatePlaylistButtonClicked);
    connect(ui->cancelPlaylistCreationButton,&QPushButton::clicked,this,&MainWindow::onCancelPlaylistCreationButtonClicked);
    connect(ui->youtubeDownloadButton,&QPushButton::clicked,this,&MainWindow::onYoutubeDownloadButtonClicked);
    connect(ui->addToQueueButton,&QPushButton::clicked,this,&MainWindow::onAddToQueueButtonClicked);
    connect(ui->copyErrorButton,&QPushButton::clicked,this,&MainWindow::onCopyErrorButtonClicked);
    connect(ui->muteButton,&QPushButton::clicked,this,&MainWindow::onMuteButtonClicked);
    connect(ui->settingsButton,&QPushButton::clicked,this,&MainWindow::onSettingsButtonClicked);

    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, [this]() {
                changeTheme(settings.getSettingsValue("theme"));
            });


    ui->sortingMethodComboBox->addItem("A-Z", AZ);
    ui->sortingMethodComboBox->addItem("Z-A", ZA);
    ui->sortingMethodComboBox->addItem("Oldest", Oldest);
    ui->sortingMethodComboBox->addItem("Newest", Newest);

    ui->sortingMethodComboBox->setCurrentIndex(currentSortMode);

    connect(ui->sortingMethodComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, [=](int index){
            currentSortMode = static_cast<SortMode>(ui->sortingMethodComboBox->itemData(index).toInt());
            sortAndFilter(currentSortMode);
    });

    connect(ui->trackSearchLine, &QLineEdit::textChanged, this, [=]() {
        sortAndFilter(currentSortMode);
    });

    showPlaylist(playlists.at(0));
}


MainWindow::~MainWindow()
{
    AppContext& context = AppContext::instance();
    if(engine.getCurrentPlaylist() != nullptr) context.setValue("last_playlist",engine.getCurrentPlaylist()->getName());
    if(engine.getCurrentSong() != nullptr) context.setValue("last_song",engine.getCurrentSong()->getNameWithType());
    context.setValue("sort_mode",QString(QMetaEnum::fromType<SortMode>().valueToKey(currentSortMode)));
    QJsonObject root;
    QJsonObject musicLib;
    QJsonArray playlistsArray;

    for (size_t i = 0; i < playlists.size(); ++i) {
        Playlist* p = playlists.at(i);
                QJsonArray songArray;
        for (const Song* song : p->getList()) {
            songArray.append(song->getNameWithType());
        }

        if (i == 0) {
            musicLib.insert("songs", songArray);
        } else {
            QJsonObject pObj;
            pObj.insert("name", p->getName());
            pObj.insert("songs", songArray);
            playlistsArray.append(pObj);
        }
    }

    root.insert("MusicLib", musicLib);
    root.insert("playlists", playlistsArray);

    QFile outputFile(playlistJsonPath);
    if (outputFile.open(QIODevice::WriteOnly)) {
        QJsonDocument doc(root);
        outputFile.write(doc.toJson(QJsonDocument::Indented));
        outputFile.close();
    } else {
        qDebug() << "Could not open file for saving:" << playlistJsonPath;
    }
    qDeleteAll(playlists);
    qDeleteAll(songHash);
    playlists.clear();
    delete ui;
}

void MainWindow::showPlaylist(Playlist* p){
    clearMusicButtonsMenu();
    currentPlaylist = p;
    if(p->getList().empty()){
        QLabel *text =  new QLabel("It looks like you don’t have any tracks here.\nYou can either download some using the downloader or import tracks to get started.");
        ui->songsListScroll->layout()->addWidget(text);
        ui->youtubeDownloader->setVisible(false);
        ui->settingsTab->setVisible(false);
        ui->playlistGridScroll->setVisible(false);
        ui->createPlaylistUI_2->setVisible(false);
        ui->songsList->setVisible(true);
        return;
    }
    if(p->getName() == "MusicLib"){
        ui->playlistNameLabel->setText("Music Library:");
        for (const auto& item : p->getList()){
            SongButton *button = new SongButton(item,SongButton::LibraryMode);
            QString name = item->getDisplayName();
            if(name.length()>100){
                name = name.left(100) + "...";
            }
            button->setText(name);
            button->setMinimumHeight(50);
            ui->songsListScroll->layout()->addWidget(button);
            connect(button, &SongButton::renameActionClicked,this,[=](){
                showRenamePopUpTrack(item);
            });
            connect(button, &SongButton::deleteActionClicked,this,[=](){
                showDeletePopUpTrack(item);
            });
            connect(button,&SongButton::customContextMenuRequested,button,[=](){
                if(item==engine.getCurrentSong()){
                    button->renameDeleteEnableDisable(false);
                }
                else{
                    button->renameDeleteEnableDisable(true);
                }
            });
            button->connectCustomRequest();
            button->addToPlaylistPrep(playlists);
            connect(button, &QPushButton::clicked, this, [=]() {
                onSongButtonClicked(item,p);
            });
            currentSongButtons.push_back(button);
        }
    }
    else{
        for (const auto& item : p->getList()){
            ui->playlistNameLabel->setText(p->getName()+":");
            SongButton *button = new SongButton(item,SongButton::PlaylistMode);
            QString name = item->getDisplayName();
            button->setText(name);
            button->setMinimumHeight(50);
            ui->songsListScroll->layout()->addWidget(button);
            connect(button, &SongButton::removeFromPlaylistActionClicked,this,[=](){
                removeFromPlaylist(item,p);
            });
            connect(button, &QPushButton::clicked, this, [=]() {
                onSongButtonClicked(item,p);
            });
            currentSongButtons.push_back(button);
        }
    }
    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    sortAndFilter(currentSortMode);
    ui->songsListScroll->layout()->addItem(spacer);
    ui->youtubeDownloader->setVisible(false);
    ui->settingsTab->setVisible(false);
    ui->playlistGridScroll->setVisible(false);
    ui->createPlaylistUI_2->setVisible(false);
    ui->songsList->setVisible(true);
}

bool compareAZ(Song *a, Song *b) {
    if(!a || !b) return false;
    return QString::compare(a->getDisplayName(), b->getDisplayName(), Qt::CaseInsensitive) < 0;
}

bool compareZA(Song *a, Song *b) {
    if(!a || !b) return false;
    return QString::compare(a->getDisplayName(), b->getDisplayName(), Qt::CaseInsensitive) > 0;
}

bool compareNewest(Song *a, Song *b) {
    if(!a || !b) return false;
    return a->getModifyDate() > b->getModifyDate();
}

bool compareOldest(Song *a, Song *b) {
    if(!a || !b) return false;
    return a->getModifyDate() < b->getModifyDate();
}

void MainWindow::sortPlaylist(Playlist *playlist, std::function<bool(Song*, Song*)> comp) {
    if(!playlist) return;
    std::vector<Song*> songs = playlist->getList();
    std::sort(songs.begin(), songs.end(), [comp](Song *a, Song *b) {
        return comp(a, b);
    });
    playlist->setList(songs);
}

void MainWindow::sortAndFilterTracks(std::function<bool(Song*, Song*)> comp){
    QString filter = ui->trackSearchLine->text().trimmed().toLower();

    if(currentPlaylist){
        sortPlaylist(currentPlaylist, comp);
        //qDebug() << currentPlaylist->getList().at(0)->getNameWithType();
    }

    std::sort(currentSongButtons.begin(), currentSongButtons.end(), [filter, comp](SongButton *aBtn, SongButton *bBtn) {
        Song *songA = aBtn->getSong();
        Song *songB = bBtn->getSong();

        if (!filter.isEmpty() && songA && songB) {
            QString nameA = songA->getDisplayName().toLower();
            QString nameB = songB->getDisplayName().toLower();

            bool startsWithA = nameA.startsWith(filter);
            bool startsWithB = nameB.startsWith(filter);

            if (startsWithA && !startsWithB) return true;
            if (!startsWithA && startsWithB) return false;
        }
        return comp(songA, songB);
    });

    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->songsListScroll->layout());
    if(!layout) return;

    QLayoutItem *spacerItem = nullptr;
    if(layout->count() > 0){
        QLayoutItem *lastItem = layout->itemAt(layout->count() - 1);
        if(lastItem && lastItem->spacerItem()){
            spacerItem = layout->takeAt(layout->count() - 1);
        }
    }

    for(SongButton *btn : currentSongButtons){
        Song *song = btn->getSong();
        if(song){
            QString name = song->getDisplayName().toLower();
            bool matches = filter.isEmpty() || name.contains(filter);
            btn->setVisible(matches);
        }
        layout->removeWidget(btn);
        layout->addWidget(btn);
    }

    if(spacerItem){
        layout->addItem(spacerItem);
    }
}


void MainWindow::sortAndFilter(SortMode mode){
    switch (mode) {
    case AZ:
        sortAndFilterTracks(compareAZ);
        break;
    case ZA:
        sortAndFilterTracks(compareZA);
        break;
    case Oldest:
        sortAndFilterTracks(compareOldest);
        break;
    case Newest:
        sortAndFilterTracks(compareNewest);
        break;
    }
}

void MainWindow::sortPlaylistByMode(Playlist *playlist, SortMode mode){
    if(!playlist) return;
    switch (mode) {
    case AZ:
        sortPlaylist(playlist, compareAZ);
        break;
    case ZA:
        sortPlaylist(playlist, compareZA);
        break;
    case Oldest:
        sortPlaylist(playlist, compareOldest);
        break;
    case Newest:
        sortPlaylist(playlist, compareNewest);
        break;
    }
}


void MainWindow::onMinimizeButtonClicked()
{
    wasMaximizedBeforeMinimize = this->isMaximized();
    this->showMinimized();
    this->style()->unpolish(this);
    this->style()->polish(this);
    for (QWidget *child : this->findChildren<QWidget*>()) {
        child->style()->unpolish(child);
        child->style()->polish(child);
    }
    this->update();
}


void MainWindow::onMaxButtonClicked()
{
    if(this->isMaximized()){
        this->showNormal();
        if (!normalGeometryCache.isNull()) {
            this->setGeometry(normalGeometryCache);
        }
        this->setProperty("hasBorder",true);
        ui->maxButton->setProperty("is_maxed",false);
        ui->centralwidget->layout()->setContentsMargins(1,1,1,1);
    }
    else{
        normalGeometryCache = this->normalGeometry();
        this->showMaximized();
        this->setProperty("hasBorder",false);
        ui->maxButton->setProperty("is_maxed",true);
        ui->centralwidget->layout()->setContentsMargins(0,0,0,0);
    }
    ui->maxButton->style()->unpolish(ui->maxButton);
    ui->maxButton->style()->polish(ui->maxButton);
    this->style()->unpolish(this);
    this->style()->polish(this);
    for (QWidget *child : this->findChildren<QWidget*>()) {
        child->style()->unpolish(child);
        child->style()->polish(child);
    }
    this->update();
}


void MainWindow::onCloseButtonClicked()
{
    QApplication::quit();
}


void MainWindow::onMusicLibButtonClicked()
{
    showPlaylist(playlists.at(0));
}

void MainWindow::onSongButtonClicked(Song* song,Playlist* a){
    if(!ui->nextButton->isEnabled()){
        ui->nextButton->setEnabled(true);
        ui->previousButton->setEnabled(true);
    }
    ui->playButton->setProperty("is_paused",false);
    ui->playButton->style()->unpolish(ui->playButton);
    ui->playButton->style()->polish(ui->playButton);
    engine.setPlaylist(a);
    if(engine.getMix()== 1){
        engine.shuffleOrder();
    }
    engine.play(song);
    lastUpdateTime = -500;
}


void MainWindow::onPlayButtonClicked()
{
    if(engine.pauseResume()==0){
        ui->playButton->setProperty("is_paused",true);
    }
    else{
        ui->playButton->setProperty("is_paused",false);
    }
    ui->playButton->style()->unpolish(ui->playButton);
    ui->playButton->style()->polish(ui->playButton);
}


void MainWindow::onNextButtonClicked()
{
    engine.next();
    ui->playButton->setProperty("is_paused",false);
    ui->playButton->style()->unpolish(ui->playButton);
    ui->playButton->style()->polish(ui->playButton);
}


void MainWindow::onPreviousButtonClicked()
{
    engine.previous();
    ui->playButton->setProperty("is_paused",false);
    ui->playButton->style()->unpolish(ui->playButton);
    ui->playButton->style()->polish(ui->playButton);
}

void MainWindow::onSongEnded()
{
    if(engine.getLoop() == 1){
        engine.next();
    }
    else if(engine.getLoop() == 2){
        engine.repeat();
    }
}


void MainWindow::setMixState(bool state)
{
    engine.setMix(state);
    AppContext::instance().setValue("shuffle", state ? "true":"false");
    if (engine.getCurrentSong() != nullptr) {
        state ? engine.shuffleOrder() : engine.unshuffleOrder();
    }
    ui->mixButton->setProperty("do_shuffle",state);
    ui->mixButton->style()->unpolish(ui->mixButton);
    ui->mixButton->style()->polish(ui->mixButton);
}

void MainWindow::setRepeatState(int state)
{
    engine.setLoop(state);
    QString mode;
    if (state == 1) {
        mode = "repeat_list";
    } else if (state == 2) {
        mode = "repeat_song";
    } else {
        engine.setLoop(0);
        mode = "no_repeat";
    }
    ui->repeatButton->setProperty("mode",mode);
    ui->repeatButton->style()->unpolish(ui->repeatButton);
    ui->repeatButton->style()->polish(ui->repeatButton);
    AppContext::instance().setValue("repeatMode", QString::number(state));
}

void MainWindow::onMixButtonClicked()
{
    setMixState(!engine.getMix());
}

void MainWindow::onRepeatButtonClicked()
{
    setRepeatState((engine.getLoop() + 1) % 3);
}


void MainWindow::onImportButtonClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("Audio Files (*.mp3 *.wav *.flac *.m4a *.opus);;All Files (*)"));
    bool success = 0;
    if (!filePath.isEmpty()) {
        QFile source(filePath);
        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.fileName();
        QFile destination(AriaStringUtil::combineWithPath(songPath,fileName));
        if(source.exists()){
            if(source.open(QIODevice::ReadOnly) && destination.open(QIODevice::WriteOnly)){
                QByteArray buffer;
                while(!source.atEnd()){
                    buffer = source.read(8192);
                    destination.write(buffer);
                }
                if(destination.exists()){
                    Song* newSong = new Song(destination.fileName());
                    songHash.insert(destination.fileName(),newSong);
                    playlists.at(0)->addToList(newSong);
                    success = 1;
                }
            }
            source.close();
            destination.close();
        }
    }
    if(currentPlaylist->getName() == playlists.at(0)->getName() && success){
        showPlaylist(playlists.at(0));
    }
}


void MainWindow::onPlaylistScrollButtonClicked()
{
    clearPlaylistButtonsVertical();
    if(ui->playlistScroll->isVisible()){
        ui->playlistScroll->setVisible(false);
        ui->playlistScrollButton->setProperty("rotated",false);
        ui->playlistScrollButton->style()->unpolish(ui->playlistScrollButton);
        ui->playlistScrollButton->style()->polish(ui->playlistScrollButton);
        ui->scrollInvSpacer->changeSize(0, 0, QSizePolicy::Fixed, QSizePolicy::Expanding);
    }
    else{
        ui->playlistScrollButton->setProperty("rotated",true);
        ui->playlistScrollButton->style()->unpolish(ui->playlistScrollButton);
        ui->playlistScrollButton->style()->polish(ui->playlistScrollButton);
        loadScrollPlaylistButtons();
    }
}

void MainWindow::loadScrollPlaylistButtons(){
    ui->scrollInvSpacer->changeSize(0, 0, QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->playlistScroll->setVisible(true);
    for (const auto& item : playlists) {
        if(item->getName() == "MusicLib"){
            continue;
        }
        PlaylistSmallButton *button = new PlaylistSmallButton;
        button->setText(item->getName());
        button->setMinimumHeight(40);
        button->setMaximumWidth(ui->playlistScroll->width()-20);
        ui->playlistScrollLayout->layout()->addWidget(button);
        connect(button, &QPushButton::clicked, this, [=]() {
            showPlaylist(item);
        });
        connect(button,&PlaylistSmallButton::renameActionClicked,this,[=](){
            showRenamePopUpPlaylist(item);
        });
        connect(button,&PlaylistSmallButton::deleteActionClicked,this,[=](){
            showDeletePopUpPlaylist(item);
        });
    }
    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    ui->playlistScrollLayout->layout()->addItem(spacer);
}

void MainWindow::onSettingsButtonClicked(){
    clearMusicButtonsCreation();
    clearMusicButtonsMenu();
    clearPlaylistButtonsGrid();
    //clearPlaylistButtonsVertical();
    ui->playlistGridScroll->setVisible(false);
    ui->settingsTab->setVisible(true);
    ui->youtubeDownloader->setVisible(false);
    ui->songsList->setVisible(false);
    ui->createPlaylistUI_2->setVisible(false);

}

void MainWindow::initPlaylistCards(){
    if(ui->playlistCardGrid->model()){
        ui->playlistCardGrid->setModel(nullptr);
        delete playlistCardSourceModel;
        playlistCardSourceModel = nullptr;
    }

    playlistCardSourceModel = new QStandardItemModel(this);
    ui->playlistCardGrid->setModel(playlistCardSourceModel);
    currentPlaylistCards.clear();


    for(const auto& item : playlists){
        if(item->getName() == "MusicLib"){
            continue;
        }

        PlaylistCard *button = new PlaylistCard(item, imagePath);

        connect(button, &PlaylistCard::mainButtonClicked, this, [=]() { showPlaylist(item); });
        connect(button, &PlaylistCard::renameActionClicked, this, [=]() { showRenamePopUpPlaylist(item); });
        connect(button, &PlaylistCard::deleteActionClicked, this, [=]() { showDeletePopUpPlaylist(item); });
        connect(button, &PlaylistCard::setImageActionClicked, this, [=]() { setUserImageToPlaylist(item); });
        connect(button, &PlaylistCard::deleteImageActionClicked, this, [=]() { deleteUserImageFromPlaylist(item); });

        QStandardItem *modelItem = new QStandardItem(item->getName());
        currentPlaylistCards.push_back(button);
        playlistCardSourceModel->appendRow(modelItem);
        ui->playlistCardGrid->setIndexWidget(modelItem->index(), button);
    }
    setPlaylistCardSizes();
}

void MainWindow::setPlaylistCardSizes(){
    int availableWidth = ui->playlistCardWrap->width();

    int targetCardWidth = 250;
    int spacing = 10;

    int cols = (availableWidth + spacing)/(targetCardWidth + spacing);
    if (cols < 1) cols = 1;

    int exactCardWidth = (availableWidth - ((cols + 1) * spacing)) / cols;

    ui->playlistCardGrid->setGridSize(QSize(exactCardWidth + spacing, exactCardWidth + spacing));

    for (std::size_t i = 0; i < currentPlaylistCards.size(); i++) {
        PlaylistCard *card = currentPlaylistCards[i];
        card->resize(exactCardWidth);
        if (playlistCardSourceModel) {
            QStandardItem *item = playlistCardSourceModel->item(static_cast<int>(i));
            if (item) {
                item->setSizeHint(QSize(exactCardWidth, exactCardWidth));
            }
        }
    }

    ui->playlistCardWrap->updateGeometry();
    ui->playlistCardWrap->update();
}

void MainWindow::onPlaylistGridButtonClicked()
{
    ui->playlistGridScroll->setVisible(true);
    ui->settingsTab->setVisible(false);
    ui->youtubeDownloader->setVisible(false);
    ui->songsList->setVisible(false);
    ui->createPlaylistUI_2->setVisible(false);
    initPlaylistCards();
}

void MainWindow::onYoutubeDownloadButtonClicked(){
    ui->playlistGridScroll->setVisible(false);
    ui->youtubeDownloader->setVisible(true);
    ui->settingsTab->setVisible(false);
    ui->songsList->setVisible(false);
    ui->createPlaylistUI_2->setVisible(false);
}


void MainWindow::startDownload() {
    ui->youtubeLinkLine->setEnabled(false);
    ui->copyErrorButton->setVisible(false);
    ui->addToQueueButton->setEnabled(false);
    isFfmpegReady([this](bool ffmpegIsPresent){
        if(!ffmpegIsPresent){
            showDownloadError("Ffmpeg is either not installed or has missing codecs. For more information visit: https://github.com/rnbtkrtc/Arialoom-Remixed");
            return;
        }
        ensureYtDlpInstalled([this](bool ytDlpReady){
            if(!ytDlpReady){
                showDownloadError("Failed to install yt-dlp");
                return;
            }
            ui->errorLabelDownloader->setText("Checking Deno...");
            ensureDenoInstalled([this](bool denoReady){
                if(!denoReady){
                    showDownloadError("Failed to install Deno");
                    return;
                }
                downloadProcess();
            });
        });
    });
}

void MainWindow::showDownloadError(const QString& errorText){
    ui->errorLabelDownloader->setText(errorText);
    ui->youtubeLinkLine->setEnabled(true);
    ui->addToQueueButton->setEnabled(true);
}


void MainWindow::downloadProcess() {
    QString url = ui->youtubeLinkLine->text().trimmed();

    if (url.contains("search_query")) {
        ui->errorLabelDownloader->setText("An error occurred!\nERROR: Invalid URL");
        ui->youtubeLinkLine->setEnabled(true);
        ui->addToQueueButton->setEnabled(true);
        return;
    }

    QString linkBehaviour = AppContext::instance().getValue("link_behaviour");
    if (linkBehaviour.isEmpty()) {
        linkBehaviour = "only_track";
    }

    ui->errorLabelDownloader->setText("Downloading... Please wait");

    QProcess *process = new QProcess(this);
    process->setProcessEnvironment(QProcessEnvironment::systemEnvironment());

    QStringList arguments;
    QString cookiesPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/cookies.txt";

    QString audioFormat = AppContext::instance().getValue("download_format");
    if (audioFormat.isEmpty()) audioFormat = "m4a";

    bool embedMetadata = AppContext::instance().getValue("embed_metadata") == "true";
    bool embedThumbnail = AppContext::instance().getValue("embed_thumbnail") == "true";

    if(audioFormat != "m4a") arguments << "-x" << "--audio-format" << audioFormat;
    else arguments << "-f" << "bestaudio[ext=m4a]";

    if(embedMetadata) arguments << "--add-metadata";
    if(embedThumbnail) arguments << "--embed-thumbnail";

    arguments << "--cookies" << cookiesPath
              << "-o" << songPath + "/%(title)s.%(ext)s";
    if(linkBehaviour == "only_track") arguments << "--no-playlist";

    arguments << url;

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, process](int exitCode, QProcess::ExitStatus exitStatus) {

                if (exitStatus == QProcess::NormalExit && exitCode == 0) {
                    ui->errorLabelDownloader->setText("Done!");
                    ui->copyErrorButton->setVisible(false);
                    synchronizeMusicLib();
                } else {
                    QString errorOutput = process->readAllStandardError();
                    if (errorOutput.isEmpty()) errorOutput = "Unknown process error.";

                    ui->errorLabelDownloader->setText("An error occurred!\n" + errorOutput);
                    ui->copyErrorButton->setVisible(true);
                }
                ui->youtubeLinkLine->setEnabled(true);
                ui->addToQueueButton->setEnabled(true);
                process->deleteLater();
            });

    connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            ui->errorLabelDownloader->setText("Error: yt-dlp not found!");
            ui->youtubeLinkLine->setEnabled(true);
            ui->addToQueueButton->setEnabled(true);
            process->deleteLater();
        }
    });

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    QString binDirPath = binFolder();

#ifdef Q_OS_WIN
    QString separator = ";";
#else
    QString separator = ":";
#endif
    env.insert("PATH", binDirPath + separator + env.value("PATH"));
    process->setProcessEnvironment(env);
    process->start(ytdlpPath, arguments);
}

void MainWindow::onAddToQueueButtonClicked(){
    startDownload();
}

void MainWindow::onCopyErrorButtonClicked(){
    QString text = ui->errorLabelDownloader->text();
    QClipboard* clipboard = QApplication::clipboard();
    clipboard->setText(text);

}

void MainWindow::synchronizeMusicLib(){
    QDir directory(songPath);
    QStringList files = directory.entryList(QDir::Files | QDir::NoDotAndDotDot);
    QSet<QString> diskFiles(files.begin(), files.end());
    auto it = songHash.begin();
    while(it != songHash.end()){
        if(!diskFiles.contains(it.key())){
            Song *song = it.value();
            songHash.erase(it++);
            delete song;
        }else{
            ++it;
        }
    }
    playlists.at(0)->clearList();
    for(const QString &fileName : as_const(files)){
        Song *song = nullptr;
        auto hashIt = songHash.constFind(fileName);
        if(hashIt != songHash.constEnd()){
            song = *hashIt;
        }else{
            song = new Song(fileName);
            songHash.insert(fileName, song);
        }
        playlists.at(0)->addToList(song);
    }
    for(std::size_t i = 1; i < playlists.size(); ++i){
        Playlist *pl = playlists.at(i);
        for(int j = pl->getList().size() - 1; j >= 0; --j){
            Song *song = pl->getList().at(j);
            if(!song || !songHash.values().contains(song)){
                pl->deleteListElement(j);
            }
        }
    }
    if(engine.getMix() == 1){
        engine.unshuffleOrder();
        engine.shuffleOrder();
    }
}
void MainWindow::onPlaylistCreateMenuButtonClicked(){
    clearMusicButtonsCreation();
    ui->songsList->setVisible(false);
    ui->settingsTab->setVisible(false);
    ui->youtubeDownloader->setVisible(false);
    ui->playlistGridScroll->setVisible(false);
    ui->createPlaylistUI_2->setVisible(true);
    for (const auto& item : playlists.at(0)->getList()) {
        GlobalCheckBox *button = new GlobalCheckBox(item);
        button->setMinimumHeight(20);
        ui->songPlaylistSelectScrollLayout->layout()->addWidget(button);
    }
    QSpacerItem *spacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    ui->songPlaylistSelectScrollLayout->layout()->addItem(spacer);


}

void MainWindow::onCreatePlaylistButtonClicked(){
    QString playlistName = ui->playlistNameLine->text();
    if(!playlistName.isEmpty()){
        for(auto &it : playlists){
            if(it->getName() == playlistName.toStdString()){
                ui->errorLabelPlaylist->setText("Playlist with this name already exists!");
                return;
            }
        }
        vector<Song*> checkedSongs;
        QLayout *layout = ui->songPlaylistSelectScrollLayout->layout();
        for (int i = 0; i < layout->count(); ++i) {
            QWidget *widget = layout->itemAt(i)->widget();
            if (widget) {
                GlobalCheckBox *checkBox = qobject_cast<GlobalCheckBox *>(widget);
                if (checkBox) {
                    if(checkBox->checkState() == Qt::Checked && checkBox->getSong()){
                        checkedSongs.push_back(checkBox->getSong());
                    }
                }
            }
        }
        playlists.push_back(new Playlist(playlistName,checkedSongs));
        onPlaylistGridButtonClicked();
        if(ui->playlistScroll->isVisible()){
            clearPlaylistButtonsVertical();
            loadScrollPlaylistButtons();
        }
    }
    else{
        ui->errorLabelPlaylist->setText("Playlist name cannot be blank!");
    }
}


void MainWindow::onCancelPlaylistCreationButtonClicked(){
    ui->createPlaylistUI_2->setVisible(false);
    ui->playlistGridScroll->setVisible(true);
}

void MainWindow::onMuteButtonClicked(){
    if(engine.isMuted()){
        engine.unmute();
        ui->muteButton->setProperty("muted", false);
    }
    else{
        engine.mute();
        ui->muteButton->setProperty("muted", true);
    }
    ui->muteButton->style()->unpolish(ui->muteButton);
    ui->muteButton->style()->polish(ui->muteButton);
}


void MainWindow::showRenamePopUpTrack(Song* song){
    RenameDialog* dialog = new RenameDialog;
    dialog->getLineEdit()->setText(song->getDisplayName());
    connect(dialog->getCancel(),&QPushButton::clicked,dialog,[dialog](){
        dialog->close();
    });
    initQDialog(dialog);
    connect(dialog->getRename(),&QPushButton::clicked,this,[=](){
        int result = checkFileNameLegality(dialog->getName());
        if(result == 3){
            dialog->getError()->setText("Name contains illegal characters!");
        }
        else if(result == 1){
            dialog->getError()->setText("Name cannot be empty!");
        }
        else if(result == 2){
            dialog->getError()->setText("Name cannot start with blank characters!");
        }
        else{
            bool trackExists = 0;
            for(Song* song : playlists.at(0)->getList()){
                QString fileName = song->getDisplayName();
                if(dialog->getName() == fileName){
                    trackExists = 1;
                    dialog->getError()->setText("A track with the same name exists!");
                    break;
                }
            }
            if(trackExists == 0){

            renameTrack(song, dialog->getName());
            dialog->close();
            }
        }
    });

    dialog->exec();
    delete dialog;
}

void MainWindow::showRenamePopUpPlaylist(Playlist* playlist){
    RenameDialog *dialog = new RenameDialog;
    connect(dialog->getCancel(),&QPushButton::clicked,dialog,[dialog](){
        dialog->close();
    });
    initQDialog(dialog);
    connect(dialog->getRename(),&QPushButton::clicked,this,[=](){
        QString newName = dialog->getName();
        if(!newName.isEmpty()){
            for(auto &it : playlists){
                if(it->getName() == newName){
                    dialog->getError()->setText("Playlist with this name already exists!");
                    return;
                }
            }
            QString imageLoc = playlist->getImageLocation();
            QFile file(imageLoc);
            if(file.exists()){
                file.rename(Playlist::getImageLocationForPlaylist(newName));
            }
            playlist->setName(newName);

            if(ui->playlistScroll->isVisible()){
                clearPlaylistButtonsVertical();
                loadScrollPlaylistButtons();
            }
            if(ui->playlistGridScroll){
                initPlaylistCards();
            }
            dialog->close();
        }
        else{
            dialog->getError()->setText("Playlist name cannot be blank!");
        }
    });
    dialog->exec();
    delete dialog;
}

void MainWindow::renameTrack(Song* originalFile,const QString& newName){
    QString extension = originalFile->getNameWithType().section('.', -1);
    QString newTrack = newName + "." + extension;
    QString newPath = AriaStringUtil::combineWithPath(songPath,newTrack);
    QFile file(originalFile->getFilePath());
    if(file.exists()){
        if (file.rename(newPath)) {
            if (QFile::exists(newPath)) {
                qDebug() << "File renamed successfully.";
                originalFile->changeName(newTrack);
                showPlaylist(currentPlaylist);
            }
            else {
                qDebug() << "Failed to rename file. New file does not exist.";
            }
        }
        else {
            qDebug() << "Failed to rename file. Error: " << file.errorString();
        }
    }
    else{
        qDebug() << "file does not exist error";
    }

}


void MainWindow::showDeletePopUpTrack(Song* song){
    DeleteDialog *dialog = new DeleteDialog;
    connect(dialog->getCancel(),&QPushButton::clicked,this,[=](){
        dialog->close();
    });
    dialog->setText(" Are you sure you want to delete this track?\nThis action will remove the track from the library and every playlist.");
    initQDialog(dialog);
    connect(dialog->getDelete(),&QPushButton::clicked,this,[=](){
        deleteTrack(song);
        dialog->close();
    });
    dialog->exec();
    delete dialog;
}

void MainWindow::showDeletePopUpPlaylist(Playlist* playlist){
    DeleteDialog *dialog = new DeleteDialog;
    connect(dialog->getCancel(),&QPushButton::clicked,this,[=](){
        dialog->close();
    });
    dialog->setText("Are you sure you want to delete this playlist?\nTracks in the playlist will remain in the library.");
    initQDialog(dialog);
    connect(dialog->getDelete(),&QPushButton::clicked,this,[=](){
        for(size_t i = 1;i<playlists.size();i++){
            if(playlists.at(i)==playlist){
                QFile file(playlist->getImageLocation());
                if(file.exists()){
                    file.remove();
                }
                if(currentPlaylist == playlists.at(i)){
                    showPlaylist(playlists.at(0));
                }
                delete playlists.at(i);
                playlists.erase(playlists.begin()+i);
                initPlaylistCards();
                break;
            }
        }
        if(ui->playlistScroll->isVisible()){
            clearPlaylistButtonsVertical();
            loadScrollPlaylistButtons();
        }
        dialog->close();
    });
    dialog->exec();
    delete dialog;
}

void MainWindow::deleteTrack(Song* song){
    QString path = song->getFilePath();
    QFile file(path);
    if(file.exists()){
        if(file.remove()){
            for(size_t i = 0;i<playlists.size();i++){
                for(size_t j = 0;j<playlists.at(i)->getList().size();j++){
                    if(playlists.at(i)->getList().at(j) == song){
                        playlists.at(i)->deleteListElement(j);
                    }
                }
            }
            songHash.remove(song->getNameWithType());
            delete song;
            showPlaylist(currentPlaylist);
        }
        else{
            qDebug() << "Error: cannot delete file.";
        }
    }
}

void MainWindow::removeFromPlaylist(Song* song,Playlist *playlist){
    for(size_t j = 0;j<playlist->getList().size();j++){
        if(playlist->getList().at(j) == song){
            playlist->deleteListElement(j);
            break;
        }
    }
    showPlaylist(playlist);
}


void MainWindow::clearMusicButtonsMenu(){
    QLayoutItem *child;
    while ((child = ui->songsListScroll->layout()->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    currentSongButtons.clear();
}

void MainWindow::clearMusicButtonsCreation(){
    QLayoutItem *child;
    while ((child = ui->songPlaylistSelectScrollLayout->layout()->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
}

void MainWindow::clearPlaylistButtonsGrid(){
    if (playlistCardSourceModel) {
        playlistCardSourceModel->removeRows(0, playlistCardSourceModel->rowCount());
        //qDebug() << currentPlaylistCards.size();
    }
    currentPlaylistCards.clear();
}

void MainWindow::clearPlaylistButtonsVertical(){
    QLayoutItem *child;
    while ((child = ui->playlistScrollLayout->layout()->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
}

void MainWindow::setUserImageToPlaylist(Playlist* playlist){
    QString userImageSource = QFileDialog::getOpenFileName(this, tr("Open File"), "", tr("Image Files (*.png *.jpg)"));
    playlist->setImage(userImageSource);
    onPlaylistGridButtonClicked();

}


void MainWindow::deleteUserImageFromPlaylist(Playlist* playlist){
    playlist->deleteImage();
    onPlaylistGridButtonClicked();
}


int MainWindow::resizeCorrectLocations(const QPointF& location){
    if(this->isMinimized() || this->isMaximized()){
        return 0;
    }
    int threshold = 5;
    int result = 0;
    if((location.x() >= threshold && location.x() < this->width()-threshold) && (location.y() >= threshold && location.y() < this->height()-threshold)){
        setCursor(Qt::ArrowCursor);
        return 0;
    }
    if(location.x() >= 0 && location.x() < threshold){ // 1 - left
        result +=1;
    }
    else if(location.x() <= this->width() && location.x() > this->width() - threshold){ // 2 - right
        result +=2;
    }
    if(location.y() <= this->height() && location.y() > this->height() - threshold){ // 3 - bot
        result +=3;
    }
    else if(location.y() >= 0 && location.y() < threshold){ // 6 - top -> not 4  or 5 but 6 since 2+3=1+4 and 2+3 = 5+0 - we need all addition combinations to be different
        result +=6;
    }
    switch(result) { //1-left 2-right 3-bottom 6-top 4-leftbottom 7-lefttop 5-rightbottom 8-righttop
         case 1:
            setCursor(Qt::SizeHorCursor);
            return 1;
        case 2:
            setCursor(Qt::SizeHorCursor);
            return 2;
        case 3:
            setCursor(Qt::SizeVerCursor);
            return 3;
        case 6:
            setCursor(Qt::SizeVerCursor);
            return 6;
        case 4: // left + bot
            setCursor(Qt::SizeBDiagCursor);
            return 4;
        case 7: // left + top
            setCursor(Qt::SizeFDiagCursor);
            return 7;
        case 5:
            setCursor(Qt::SizeFDiagCursor);
            return 5;
        case 8:
            setCursor(Qt::SizeBDiagCursor);
            return 8;
    }
    return 0;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {

        Qt::Edges edges;

        switch (resizeMouseCond) {
        case 1: edges = Qt::LeftEdge; break;
        case 2: edges = Qt::RightEdge; break;
        case 3: edges = Qt::BottomEdge; break;
        case 6: edges = Qt::TopEdge; break;
        case 4: edges = Qt::LeftEdge  | Qt::BottomEdge; break;
        case 7: edges = Qt::LeftEdge  | Qt::TopEdge; break;
        case 5: edges = Qt::RightEdge | Qt::BottomEdge; break;
        case 8: edges = Qt::RightEdge | Qt::TopEdge; break;
        default: return;
        }

        if (window()->windowHandle()){
            window()->windowHandle()->startSystemResize(edges);
        }
        event->accept();
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if ((obj == ui->closeButton || obj == ui->maxButton || obj == ui->minimizeButton)
        && event->type() == QEvent::MouseButtonPress)
    {
        if (resizeMouseCond != 0) {
            QCoreApplication::sendEvent(this, event);
            return true;
        }
    }

    return QObject::eventFilter(obj, event);
}

void MainWindow::updateThemeinSheet(QString themeName) {
    QString newSheet = this->originalStyle;
    QString targetLabel = "[theme=\"" + themeName + "\"]";

    QRegularExpression varBlockExpr("VARS_START(.*)VARS_END", QRegularExpression::DotMatchesEverythingOption);
    QRegularExpressionMatch match = varBlockExpr.match(newSheet);

    if (match.hasMatch()){
        QStringList lines = match.captured(1).split("\n", Qt::SkipEmptyParts);
        for (const QString &line : as_const(lines)) {
            if (line.contains(targetLabel)) {
                QStringList parts = line.split("|", Qt::SkipEmptyParts);
                for (int i = 1; i < parts.size(); ++i) {
                    QStringList pair = parts[i].split("->");
                    if (pair.size() == 2) {
                        QString varName = pair[0].trimmed();
                        QString varValue = pair[1].trimmed();
                        newSheet.replace(varName, varValue);
                    }
                }
                break;
            }
        }
        this->setStyleSheet(newSheet);
    }
}

void MainWindow::changeTheme(const QString& newTheme){
    QString theme;
    if(newTheme == "auto"){
        Qt::ColorScheme scheme = QGuiApplication::styleHints()->colorScheme();
        if(scheme == Qt::ColorScheme::Dark){
            theme = "dark";
        }else if(scheme == Qt::ColorScheme::Light){
            theme = "light";
        }
        else{
            theme = "dark";
        }
    }
    else{
        theme = newTheme.toLower();
    }
    this->setProperty("theme", theme);
    this->updateThemeinSheet(theme);
    this->style()->unpolish(this);
    this->style()->polish(this);
    for (QWidget *child : this->findChildren<QWidget*>()) {
        child->style()->unpolish(child);
        child->style()->polish(child);
    }
    this->update();
}

void MainWindow::changeBorderShape(const QString& newBorderShape){
    this->setProperty("borderShape", newBorderShape);
    this->style()->unpolish(this);
    this->style()->polish(this);
    for (QWidget *child : this->findChildren<QWidget*>()) {
        child->style()->unpolish(child);
        child->style()->polish(child);
    }
    this->update();
}

void MainWindow::restoreValuesAtStart()
{
    AppContext& context = AppContext::instance();
    if(context.getValue("remember_state") == "true"){
        QString audioString = context.getValue("audio");
        if(!audioString.isEmpty()){
            int audio = audioString.toInt();
            ui->audioSlider->setSliderPosition(audio);
            engine.setAndUpdateVolume(audio);
        }

        QString mixString = context.getValue("shuffle");
        if(!mixString.isEmpty()){
            setMixState(mixString == "true");
        }

        QString repeatString = context.getValue("repeatMode");
        if(!repeatString.isEmpty()){
            setRepeatState(repeatString.toInt());
        }
    }

    if(context.getValue("remember_sort") == "true"){
        bool ok = false;
        QString sortMode = context.getValue("sort_mode");
        int enumValue = QMetaEnum::fromType<SortMode>().keyToValue(sortMode.toUtf8().constData(), &ok);

        if(ok){
            currentSortMode = static_cast<SortMode>(enumValue);
        }else{
            currentSortMode = AZ;
        }
    }
    else{
        currentSortMode = AZ;
    }

    if(context.getValue("remember_song") == "true"){
        QString playlistName = context.getValue("last_playlist");
        QString songName = context.getValue("last_song");
        Song* song = songHash[songName];


        auto playlistIt = std::find_if(playlists.begin(), playlists.end(), [&](const Playlist* p) {
            return p && p->getName() == playlistName;
        });

        if (playlistIt != playlists.end()) {

            auto songs = (*playlistIt)->getList();
            auto songIt = std::find(songs.begin(), songs.end(), song);
            if (songIt != songs.end()) {
                ui->nextButton->setEnabled(true);
                ui->previousButton->setEnabled(true);
                ui->playButton->setProperty("is_paused",true);
                ui->playButton->style()->unpolish(ui->playButton);
                ui->playButton->style()->polish(ui->playButton);
                sortPlaylistByMode(*playlistIt,currentSortMode);
                engine.setPlaylist(*playlistIt);
                engine.setSong(song);
                engine.pause();
            }
        }
    }


}


void MainWindow::initQDialog(QDialog* dialog){
    dialog->setStyleSheet(this->styleSheet());
    dialog->setProperty("theme",this->property("theme"));
    dialog->style()->unpolish(dialog);
    dialog->style()->polish(dialog);
    QPoint mousePos = QCursor::pos();
    QRect screenRect = QGuiApplication::screenAt(mousePos)->geometry();
    int targetX = mousePos.x() - (dialog->width() / 2);
    int targetY = mousePos.y() - (dialog->height() / 2);
    int x = qBound(screenRect.left(), targetX, screenRect.right() - dialog->width());
    int y = qBound(screenRect.top(), targetY, screenRect.bottom() - dialog->height());
    dialog->move(x, y);
}

void MainWindow::unzipFile(const QString &zipPath, const QString &extractDir, std::function<void(bool)> callback) {
    QFileInfo zipFile(zipPath);
    if (!zipFile.exists()) {
        callback(false);
        return;
    }

    QDir dir;
    if (!dir.exists(extractDir)) {
        dir.mkpath(extractDir);
    }

    QProcess *process = new QProcess();

#ifdef Q_OS_WIN
    QStringList args;
    args << "-NoProfile" << "-NonInteractive" << "-Command"
         << QString("Expand-Archive -Path \"%1\" -DestinationPath \"%2\" -Force").arg(zipPath, extractDir);
    process->start("powershell", args);
#else
    QStringList args;
    args << "-xf" << zipPath << "-C" << extractDir;
    process->start("tar", args);
#endif

    QObject::connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                     [process, callback](int exitCode, QProcess::ExitStatus status){
                         bool success = (status == QProcess::NormalExit && exitCode == 0);
                         process->deleteLater();
                         callback(success);
                     });
}

void MainWindow::downloadFile(const QUrl &url, const QString &savePath, std::function<void(bool)> callback) {
    QDir().mkpath(QFileInfo(savePath).path());

    QFile *file = new QFile(savePath);
    if (!file->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning() << "Failed to open save file:" << savePath << file->errorString();
        delete file;
        callback(false);
        return;
    }

    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = manager->get(request);

    connect(reply, &QNetworkReply::readyRead, this, [reply, file]() {
        if (file->isOpen()) {
            file->write(reply->readAll());
        }
    });

    connect(reply, &QNetworkReply::finished, this, [reply, file, savePath, callback, manager]() {
        if (file->isOpen()) {
            file->write(reply->readAll());
            file->flush();
            file->close();
        }

        bool ok = (reply->error() == QNetworkReply::NoError);
        if (!ok) {
            qWarning() << "Download failed:" << reply->errorString();
            QFile::remove(savePath);
        } else {
            QFile::setPermissions(savePath,
                                  QFileDevice::ExeOwner | QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        }

        file->deleteLater();
        reply->deleteLater();
        manager->deleteLater();
        callback(ok);
    });
}

QString MainWindow::binFolder() {
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/bin";
    QDir().mkpath(path);
    return path;
}

void MainWindow::isFfmpegReady(std::function<void(bool)> callback) {
    QProcess* check = new QProcess();
    ui->errorLabelDownloader->setText("Checking ffmpeg...");
    connect(check, &QProcess::errorOccurred, this, [check,callback]() {
        callback(false);
        check->deleteLater();
    });
    connect(check, &QProcess::finished, this, [check,callback]() {
        QString output = check->readAllStandardOutput();
        callback(output.contains("--enable-libmp3lame"));
        check->deleteLater();
    });
    check->start("ffmpeg", QStringList() << "-version");
}


UpdateCheck MainWindow::checkUpdateInterval(const QString &versionPath, const QString &settingsKey) {
    QString version = "-1";
    QString dateStr = "-1";
    if (QFile::exists(versionPath)) {
        QFile f(versionPath);
        if (f.open(QIODevice::ReadOnly)) {
            QTextStream in(&f);
            version = in.readLine().trimmed();
            dateStr = in.readLine().trimmed();
            f.close();
        }
    }

    QDate lastUpdateDate = QDate::fromString(dateStr, "yyyy-MM-dd");
    if(lastUpdateDate.isValid()){
        QDate today = QDate::currentDate();
        int checkInterval = AriaStringUtil::getUpdateThreshold(settings.getSettingsValue(settingsKey));
        //qDebug() << lastUpdateDate.daysTo(today) << " " << checkInterval;
        if(version != "-1" && lastUpdateDate.daysTo(today) <= checkInterval){
            return {true,version};
        }
    }
    return {false, version};
}


void MainWindow::ensureYtDlpInstalled(std::function<void(bool)> callback) {
#ifdef Q_OS_WIN
    QUrl url("https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp.exe");
#else
    QUrl url("https://github.com/yt-dlp/yt-dlp/releases/latest/download/yt-dlp");
#endif
    ui->errorLabelDownloader->setText("Checking yt-dlp...");
    QString repo = "yt-dlp/yt-dlp";
    QString versionFilePath = QDir(binFolder()).filePath("yt-dlp.version");

    UpdateCheck check = checkUpdateInterval(versionFilePath,"update_ytdlp");
    if(check.canSkip){
        callback(true);
        return;
    }
    QString installedVersion = check.version;


    checkLatestGitHubRelease(repo, [installedVersion,url,versionFilePath,callback,this](const QString &latestVersion){
        if (latestVersion.isEmpty() || installedVersion == latestVersion) {
            qDebug() << "yt-dlp is up to date:" << installedVersion;
            callback(true);
            return;
        }
        qDebug() << "Downloading/updating yt-dlp to version" << latestVersion;
        if(installedVersion == "-1") ui->errorLabelDownloader->setText("Downloading yt-dlp...");
        else ui->errorLabelDownloader->setText("Updating yt-dlp...");
        downloadFile(url, ytdlpPath, [ versionFilePath, latestVersion, callback](bool success) {
            if (success) {
                QFile::setPermissions(ytdlpPath,QFileDevice::ExeOwner | QFileDevice::ReadOwner | QFileDevice::WriteOwner);
                QFile versionFile(versionFilePath);
                if (versionFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                    QTextStream out(&versionFile);
                    out << latestVersion.toUtf8() << "\n";
                    out << QDate::currentDate().toString("yyyy-MM-dd");
                    versionFile.close();
                }
                qDebug() << "yt-dlp installed/updated at" << ytdlpPath;
            } else {
                qDebug() << "Failed to download yt-dlp";
            }
            callback(success);
        });
    });
}

bool isDenoInstalled() {
    QString pathVar = QProcessEnvironment::systemEnvironment().value("PATH");
#ifdef Q_OS_WIN
    QStringList paths = pathVar.split(';');
    QString exeName = "deno.exe";
#else
    QStringList paths = pathVar.split(':');
    QString exeName = "deno";
#endif
    for (const QString &path : as_const(paths)) {
        QFileInfo check(path + "/" + exeName);
        if (check.exists() && check.isExecutable()) {
            return true;
        }
    }
    return false;

}


void MainWindow::ensureDenoInstalled(std::function<void(bool)> callback) {
    if(settings.getSettingsValue("use_system_deno") == "true" && isDenoInstalled()) { callback(true); return; }
    QString repo = "denoland/deno";
#ifdef Q_OS_WIN
    QUrl url("https://github.com/denoland/deno/releases/latest/download/deno-x86_64-pc-windows-msvc.zip");
#else
    QUrl url("https://github.com/denoland/deno/releases/latest/download/deno-x86_64-unknown-linux-gnu.zip");
#endif

    ui->errorLabelDownloader->setText("Checking deno...");

    QString versionFilePath = QDir(binFolder()).filePath("deno.version");
    UpdateCheck check = checkUpdateInterval(versionFilePath,"update_deno");
    if(check.canSkip){
        callback(true);
        return;
    }
    QString installedVersion = check.version;

    QString tempZip = QDir::temp().filePath("deno.zip");
    QFile::setPermissions(tempZip, QFileDevice::ExeOwner | QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    checkLatestGitHubRelease(repo, [this,installedVersion, url, tempZip, versionFilePath,callback](const QString &latestVersion){
        if (latestVersion.isEmpty() || installedVersion == latestVersion) {
            qDebug() << "deno is up to date:" << installedVersion;
            callback(true);
            return;
        }
        if(installedVersion == "-1") ui->errorLabelDownloader->setText("Downloading deno...");
        else ui->errorLabelDownloader->setText("Updating deno...");
        downloadFile(url, tempZip, [this, tempZip,versionFilePath,latestVersion ,callback](bool success){
            if (!success) { callback(false); return; }
            unzipFile(tempZip, QFileInfo(denoPath).absolutePath(), [versionFilePath, tempZip, latestVersion, callback](bool ok){
                if (!ok) { callback(false); return; }
                QFile::setPermissions(denoPath,
                                      QFileDevice::ExeOwner | QFileDevice::ReadOwner | QFileDevice::WriteOwner);
                QFile::remove(tempZip);
                QFile versionFile(versionFilePath);
                if (versionFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                    QTextStream out(&versionFile);
                    out << latestVersion.toUtf8() << "\n";
                    out << QDate::currentDate().toString("yyyy-MM-dd");
                    versionFile.close();
                }
                callback(true);
            });
        });
    });
}

void MainWindow::checkLatestGitHubRelease(const QString &repo, std::function<void(const QString &)> callback) {
    QNetworkAccessManager *manager = new QNetworkAccessManager();
    QNetworkRequest request(QUrl("https://api.github.com/repos/" + repo + "/releases/latest"));
    request.setRawHeader("User-Agent", "ArialoomRemix");

    QNetworkReply *reply = manager->get(request);
    QObject::connect(reply, &QNetworkReply::finished, [reply, callback, manager]() {
        if (reply->error() != QNetworkReply::NoError) {
            callback("");
        } else {
            QJsonDocument json = QJsonDocument::fromJson(reply->readAll());
            QString latest = json["tag_name"].toString().trimmed();
            callback(latest);
        }
        reply->deleteLater();
        manager->deleteLater();
    });
}

void MainWindow::updateTooltipPosition(int position) {
    QTime time = QTime::fromMSecsSinceStartOfDay(position);
    QString timeText = (position >= 3600000) ? time.toString("hh:mm:ss") : time.toString("mm:ss");
    timeTooltipLabel->setText(timeText);
    timeTooltipLabel->adjustSize();

    QStyleOptionSlider opt;
    opt.initFrom(ui->songSlider);
    opt.subControls = QStyle::SC_SliderHandle;
    opt.minimum = ui->songSlider->minimum();
    opt.maximum = ui->songSlider->maximum();
    opt.sliderPosition = position;
    opt.orientation = ui->songSlider->orientation();
    opt.upsideDown = ui->songSlider->invertedAppearance();

    opt.pageStep = ui->songSlider->pageStep();
    opt.rect = ui->songSlider->rect();

    QRect handleRect = ui->songSlider->style()->subControlRect(
        QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, ui->songSlider);
    QPoint handleCenterInParent = ui->songSlider->mapTo(this, handleRect.center());

    int localX = handleCenterInParent.x() - (timeTooltipLabel->width() / 2);
    QPoint sliderTopLeft = ui->songSlider->mapTo(this, QPoint(0, 0));
    int minX = sliderTopLeft.x();
    int maxX = sliderTopLeft.x() + ui->songSlider->width() - timeTooltipLabel->width();
    localX = qBound(minX, localX, maxX);

    int localY = sliderTopLeft.y() - timeTooltipLabel->height();

    QPoint targetPos(localX, localY);
    timeTooltipLabel->move(targetPos);
    //qDebug() << "debug" << targetPos;
}

void MainWindow::changeEvent(QEvent *event)
{
    if(event->type() == QEvent::WindowStateChange){ //special handling for max -> minimize -> reappear for frameless windows
        auto *se = static_cast<QWindowStateChangeEvent *>(event);
        if((se->oldState() & Qt::WindowMinimized) && !this->isMinimized()){
            if(wasMaximizedBeforeMinimize){
                this->showMaximized();
                wasMaximizedBeforeMinimize = false;
            }
        }
    }
    QMainWindow::changeEvent(event);
}
