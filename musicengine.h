#ifndef MUSICENGINE_H
#define MUSICENGINE_H
#include <vector>
#include <QMediaPlayer>
#include "playlist.h"

using namespace std;
class MusicEngine
{
public:
    MusicEngine();
    ~MusicEngine();
    void shuffleOrder();
    void unshuffleOrder();
    void play(Song*, int position = 0);
    int pauseResume();
    void next();
    void previous();
    void repeat();
    void setPlaylist(Playlist *);
    QMediaPlayer* getPlayer();
    int getLoop();
    int getMix();
    Song* getCurrentSong();
    QString getCurrentSongName();
    Playlist* getCurrentPlaylist();
    void setLoop(int);
    void setMix(int);
    void setAndUpdateVolume(float);
    void mute();
    void unmute();
    bool isMuted();
    void setSong(Song*, int position = 0);
    void setSongTime(int position);
    void pause();
    void resume();
public slots:
    void handlePlayerError(QMediaPlayer::Error error);
private:
    Playlist* playlist;
    vector<Song*> playOrder;
    vector<Song*> purePlayOrder;
    int playOrderCursor;
    Song* currentSong = nullptr;
    QMediaPlayer *player;
    QAudioOutput * audio;
    int loop = 0; // 0= no loop | 1= loop list|  2 = loop song
    int mixed = 0; // 0 = no mix | 1 = mix
    float volume = 0.5;
    void addToPlaylistCursor(int val);
    int consecutiveErrors = 0;
};

#endif // MUSICENGINE_H
