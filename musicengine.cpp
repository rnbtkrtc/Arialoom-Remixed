#include "musicengine.h"
#include "qdir.h"
#include <algorithm>
#include <QAudioOutput>
#include <random>
#include <QObject>
#include <QMediaPlayer>

using namespace std;

MusicEngine::MusicEngine() {
    player = new QMediaPlayer;
    audio = new QAudioOutput;
    audio->setVolume(0.5);
    player->setAudioOutput(audio);
    QObject::connect(player, &QMediaPlayer::errorOccurred, [this](QMediaPlayer::Error error){
        this->handlePlayerError(error);
    });
    QObject::connect(player, &QMediaPlayer::playbackStateChanged, [this](QMediaPlayer::PlaybackState state){
        if (state == QMediaPlayer::PlayingState) {
            this->consecutiveErrors = 0;
        }
    });
}

MusicEngine::~MusicEngine(){
    delete audio;
    delete player;
}

void MusicEngine::setPlaylist(Playlist* playlist){
    playOrder = playlist->getList();
    this->playlist = playlist;
}

void MusicEngine::play(Song* song, int position){
    setSong(song,position);
    player->play();
}

void MusicEngine::setSong(Song* song,int position){
    //qDebug() << song;
    auto it = find(playOrder.begin(),playOrder.end(),song);
    if(it!=playOrder.end()){
        playOrderCursor = distance(playOrder.begin(),it);
    }
    else
    {
        qDebug() << "error";
        return;
    }
    currentSong = song;
    player->setSource(QUrl::fromLocalFile(song->getFilePath()));
    player->setPosition(position);
}

void MusicEngine::setSongTime(int position){
    player->setPosition(position);
}



int MusicEngine::pauseResume(){
    if(player->playbackState() == QMediaPlayer::PlayingState){
        player->pause();
        return 0;
    }
    else if(player->playbackState() == QMediaPlayer::PausedState){
        player->play();
        return 1;
    }
    else{
        return 2;
    }
}

void MusicEngine::pause(){
    player->pause();
}

void MusicEngine::resume(){
    player->play();
}

void MusicEngine::next(){
    addToPlaylistCursor(1);
    currentSong = playOrder.at(playOrderCursor);
    play(currentSong);
}

void MusicEngine::addToPlaylistCursor(int val){
    if(playOrderCursor != int(playOrder.size()-1)){
        playOrderCursor += val;
    }
    else{
        playOrderCursor = 0;
    }
}

void MusicEngine::previous(){
    if(playOrderCursor != 0){
        playOrderCursor--;
    }
    else{
        playOrderCursor = playOrder.size()-1;
    }
    currentSong = playOrder.at(playOrderCursor);
    play(currentSong);
}

void MusicEngine::repeat(){
    play(playOrder.at(playOrderCursor));
}

QMediaPlayer* MusicEngine::getPlayer(){
    return player;
}

int MusicEngine::getLoop(){
    return loop;
}

int MusicEngine::getMix(){
    return mixed;
}

Song* MusicEngine::getCurrentSong(){
    return currentSong;
}


QString MusicEngine::getCurrentSongName(){
    return currentSong->getDisplayName();
}

Playlist* MusicEngine::getCurrentPlaylist()
{
    return playlist;
}

void MusicEngine::setLoop(int n){
    loop = n;
}

void MusicEngine::setMix(int n){
    mixed = n;
}

void MusicEngine::shuffleOrder(){
    purePlayOrder = playOrder;
    auto rd = random_device {};
    auto rng = default_random_engine { rd() };
    shuffle(begin(playOrder), end(playOrder), rng);
    auto it = find(playOrder.begin(),playOrder.end(),currentSong);
    if(it!=playOrder.end()){
        playOrderCursor = distance(playOrder.begin(),it);
    }

}

void MusicEngine::unshuffleOrder(){
    playOrder = purePlayOrder;
    auto it = find(playOrder.begin(),playOrder.end(),currentSong);
    if(it!=playOrder.end()){
        playOrderCursor = distance(playOrder.begin(),it);
    }
}

void MusicEngine::setAndUpdateVolume(float vol){
    volume = vol;
    audio->setVolume(vol/100);
    qDebug() << vol;
}

void MusicEngine::mute(){
    audio->setMuted(true);
}

void MusicEngine::unmute(){
    audio->setMuted(false);
}

bool MusicEngine::isMuted(){
    return audio->isMuted();
}

void MusicEngine::handlePlayerError(QMediaPlayer::Error error) {
    if (error == QMediaPlayer::ResourceError || error == QMediaPlayer::FormatError) {
        consecutiveErrors++;

        if (consecutiveErrors >= int(playOrder.size())) {
            qWarning() << "All songs in the playlist are unplayable. Stopping playback.";
            player->stop();
            consecutiveErrors = 0;
            return;
        }
        qWarning() << "Playback failed, skipping to next song. Consecutive errors:" << consecutiveErrors;
        next();
    }
}
