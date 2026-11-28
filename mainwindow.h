#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QApplication>
#include <QMainWindow>
#include "playlistcard.h"
#include "qlabel.h"
#include "songbutton.h"
#include "musicengine.h"
#include <vector>
#include "playlist.h"
#include "qstandarditemmodel.h"
#include "settings.h"
#include <QPainter>
#include <QMouseEvent>
#include <QSortFilterProxyModel>


struct UpdateCheck {
    bool canSkip;
    QString version;
};


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum SortMode{
        AZ,
        ZA,
        Oldest,
        Newest
    };
    Q_ENUM(SortMode)


    MainWindow(const QString&,QWidget *parent = nullptr);
    ~MainWindow();

    void showPlaylist(Playlist*);
    void clearMusicButtonsMenu();
    void clearMusicButtonsCreation();
    void downloadProcess();
    void clearPlaylistButtonsGrid();
    void clearPlaylistButtonsVertical();
    void synchronizeMusicLib();
    void renameTrack(Song* originalFile,const QString& newName);
    void deleteTrack(Song* song);
    void setUserImageToPlaylist(Playlist*);
    void deleteUserImageFromPlaylist(Playlist*);
    void initPlaylistCards();
    void setPlaylistCardSizes();
    int resizeCorrectLocations(const QPointF&);
    void loadScrollPlaylistButtons();
    void initQDialog(QDialog* dialog);
    void startDownload();
    void downloadFile(const QUrl &url, const QString &savePath, std::function<void(bool)> callback);
    QString binFolder();
    void ensureYtDlpInstalled(std::function<void(bool)> callback);
    void ensureDenoInstalled(std::function<void(bool)> callback);
    void isFfmpegReady(std::function<void(bool)> callback);
    void showDownloadError(const QString& errorText);
    void unzipFile(const QString &zipPath, const QString &extractDir, std::function<void(bool)> callback);
    void checkLatestGitHubRelease(const QString &repo, std::function<void(const QString &)> callback);
    UpdateCheck checkUpdateInterval(const QString &versionPath, const QString &settingKey);
    void setupSettings();
    void updateThemeinSheet(QString themeName);
    void changeTheme(const QString& newTheme);
    void changeBorderShape(const QString& newBorderShape);
    void restoreValuesAtStart();
    void updateTooltipPosition(int pos);

    void sortAndFilterTracks(std::function<bool (Song*, Song*)> comp);
    void sortPlaylist(Playlist *playlist, std::function<bool(Song*, Song*)> comp);
    void sortAndFilter(SortMode mode);
    void sortPlaylistByMode(Playlist *playlist, SortMode mode);


    QString static playlistJsonPath;
    QString static songPath;
    QString static imagePath;
    QString static ytdlpPath;
    QString static denoPath;

    void setRepeatState(int state);
    void setMixState(bool state);
protected:
    void mousePressEvent(QMouseEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
    void changeEvent(QEvent *event) override;


private slots:
    void onMinimizeButtonClicked();

    void onMaxButtonClicked();

    void onCloseButtonClicked();

    void onMusicLibButtonClicked();

    void onSongButtonClicked(Song* , Playlist*);

    void onPlayButtonClicked();

    void onNextButtonClicked();

    void onPreviousButtonClicked();

    void onSongEnded();

    void onMixButtonClicked();

    void onRepeatButtonClicked();

    void onImportButtonClicked();

    void onPlaylistScrollButtonClicked();

    void onPlaylistGridButtonClicked();

    void onYoutubeDownloadButtonClicked();

    void onSettingsButtonClicked();

    void onAddToQueueButtonClicked();

    void onCopyErrorButtonClicked();

    void onPlaylistCreateMenuButtonClicked();

    void onCreatePlaylistButtonClicked();

    void onCancelPlaylistCreationButtonClicked();

    void onMuteButtonClicked();

    void showRenamePopUpTrack(Song* path);

    void showRenamePopUpPlaylist(Playlist *playlist);

    void showDeletePopUpTrack(Song* path);

    void showDeletePopUpPlaylist(Playlist *playlist);

    void removeFromPlaylist(Song* path,Playlist *playlist);

private:
    Ui::MainWindow *ui;
    vector<Playlist*> playlists;
    Playlist *currentPlaylist;
    MusicEngine engine;
    int requiredUpdateTime = 100;
    int lastUpdateTime = -100;
    int sliderHoldFlag = 0;
    int resizeMouseCond = 0;
    QLabel* timeTooltipLabel;
    QPointF dragStartPosition;
    QPointF topLeft;
    QPointF botRight;
    Settings settings;
    QString originalStyle;
    QStandardItemModel *playlistCardSourceModel = nullptr;
    std::vector<SongButton*> currentSongButtons;
    std::vector<PlaylistCard*> currentPlaylistCards;
    QHash<QString, Song*> songHash;
    SortMode currentSortMode;

    QRect normalGeometryCache;
    bool wasMaximizedBeforeMinimize = false;
};
#endif // MAINWINDOW_H
