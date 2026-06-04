#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QList>
#include "MusicTrack.h"

/**
 * @brief 音乐播放器
 *
 * 封装Qt6的QMediaPlayer和QAudioOutput，提供音乐播放控制。
 * 维护播放列表，支持播放/暂停、上下曲切换、音量调节。
 */
class MusicPlayer : public QObject
{
    Q_OBJECT

public:
    enum PlaybackState {
        Stopped,
        Playing,
        Paused
    };
    Q_ENUM(PlaybackState)

    explicit MusicPlayer(QObject *parent = nullptr);

    /// 播放指定URL的音乐
    void play(const QString &url);

    /// 播放指定索引的歌曲
    void playAt(int index);

    /// 暂停播放
    void pause();

    /// 停止播放
    void stop();

    /// 恢复播放
    void resume();

    /// 下一曲
    void next();

    /// 上一曲
    void previous();

    /// 设置音量 (0-100)
    void setVolume(int percent);
    int volume() const;

    /// 设置播放位置
    void setPosition(qint64 ms);
    qint64 position() const;
    qint64 duration() const;

    /// 设置播放列表
    void setPlaylist(const QList<MusicTrack> &tracks);
    void addToPlaylist(const MusicTrack &track);
    void clearPlaylist();

    /// 获取当前播放状态
    PlaybackState playbackState() const;

    /// 获取当前曲目
    MusicTrack currentTrack() const;
    int currentIndex() const;

signals:
    void stateChanged(MusicPlayer::PlaybackState state);
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void currentTrackChanged(const MusicTrack &track);
    void playbackFinished();
    void errorOccurred(const QString &error);

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
    void onErrorOccurred(QMediaPlayer::Error error, const QString &errorString);

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    QList<MusicTrack> m_playlist;
    int m_currentIndex;
    PlaybackState m_state;
};

#endif // MUSICPLAYER_H
