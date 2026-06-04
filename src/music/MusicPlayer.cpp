#include "MusicPlayer.h"
#include "Logger.h"

MusicPlayer::MusicPlayer(QObject *parent)
    : QObject(parent)
    , m_currentIndex(-1)
    , m_state(Stopped)
{
    m_audioOutput = new QAudioOutput(this);
    m_audioOutput->setVolume(0.5);

    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audioOutput);

    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &MusicPlayer::onMediaStatusChanged);
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &MusicPlayer::onPlaybackStateChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &MusicPlayer::positionChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &MusicPlayer::durationChanged);
    connect(m_player, &QMediaPlayer::errorOccurred,
            this, &MusicPlayer::onErrorOccurred);

    Logger::instance()->info("MusicPlayer", "音乐播放器初始化完成");
}

void MusicPlayer::play(const QString &url)
{
    Logger::instance()->info("MusicPlayer", "播放: " + url);
    m_player->setSource(QUrl(url));
    m_player->play();
}

void MusicPlayer::playAt(int index)
{
    if (index < 0 || index >= m_playlist.size()) return;

    m_currentIndex = index;
    const MusicTrack &track = m_playlist[index];

    Logger::instance()->info("MusicPlayer",
        QString("播放第%1首: %2 - %3")
            .arg(index + 1).arg(track.artist(), track.title()));

    emit currentTrackChanged(track);
    play(track.playUrl());
}

void MusicPlayer::pause()
{
    if (m_state == Playing) {
        m_player->pause();
        m_state = Paused;
        emit stateChanged(m_state);
    }
}

void MusicPlayer::stop()
{
    m_player->stop();
    m_state = Stopped;
    emit stateChanged(m_state);
}

void MusicPlayer::resume()
{
    if (m_state == Paused) {
        m_player->play();
        m_state = Playing;
        emit stateChanged(m_state);
    }
}

void MusicPlayer::next()
{
    if (m_playlist.isEmpty()) return;

    int nextIndex = m_currentIndex + 1;
    if (nextIndex >= m_playlist.size()) {
        nextIndex = 0;  // 循环到第一首
    }
    playAt(nextIndex);
}

void MusicPlayer::previous()
{
    if (m_playlist.isEmpty()) return;

    int prevIndex = m_currentIndex - 1;
    if (prevIndex < 0) {
        prevIndex = m_playlist.size() - 1;  // 循环到最后一首
    }
    playAt(prevIndex);
}

void MusicPlayer::setVolume(int percent)
{
    m_audioOutput->setVolume(qBound(0, percent, 100) / 100.0);
}

int MusicPlayer::volume() const
{
    return qRound(m_audioOutput->volume() * 100);
}

void MusicPlayer::setPosition(qint64 ms)
{
    m_player->setPosition(ms);
}

qint64 MusicPlayer::position() const
{
    return m_player->position();
}

qint64 MusicPlayer::duration() const
{
    return m_player->duration();
}

void MusicPlayer::setPlaylist(const QList<MusicTrack> &tracks)
{
    m_playlist = tracks;
    m_currentIndex = -1;
    Logger::instance()->info("MusicPlayer",
        QString("播放列表已更新，共%1首歌曲").arg(tracks.size()));
}

void MusicPlayer::addToPlaylist(const MusicTrack &track)
{
    m_playlist.append(track);
}

void MusicPlayer::clearPlaylist()
{
    stop();
    m_playlist.clear();
    m_currentIndex = -1;
}

MusicPlayer::PlaybackState MusicPlayer::playbackState() const
{
    return m_state;
}

MusicTrack MusicPlayer::currentTrack() const
{
    if (m_currentIndex >= 0 && m_currentIndex < m_playlist.size()) {
        return m_playlist[m_currentIndex];
    }
    return MusicTrack();
}

int MusicPlayer::currentIndex() const
{
    return m_currentIndex;
}

void MusicPlayer::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        emit playbackFinished();
        next();  // 自动播放下一首
    }
}

void MusicPlayer::onPlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    // Qt6的状态映射
    switch (state) {
    case QMediaPlayer::PlayingState:
        m_state = Playing;
        break;
    case QMediaPlayer::PausedState:
        m_state = Paused;
        break;
    case QMediaPlayer::StoppedState:
        m_state = Stopped;
        break;
    }
    emit stateChanged(m_state);
}

void MusicPlayer::onErrorOccurred(QMediaPlayer::Error error, const QString &errorString)
{
    Q_UNUSED(error)
    QString msg = "播放错误: " + errorString;
    Logger::instance()->error("MusicPlayer", msg);
    emit errorOccurred(msg);
}
