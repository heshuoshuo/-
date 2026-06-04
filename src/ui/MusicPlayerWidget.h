#ifndef MUSICPLAYERWIDGET_H
#define MUSICPLAYERWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include "MusicTrack.h"

/**
 * @brief 音乐播放界面组件
 *
 * 包含搜索栏、歌曲列表、播放控制和进度条。
 */
class MusicPlayerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MusicPlayerWidget(QWidget *parent = nullptr);

    /// 显示搜索结果
    void showSearchResults(const QList<MusicTrack> &tracks);

    /// 更新播放状态
    void updatePlaybackState(bool isPlaying);

    /// 更新当前曲目信息
    void updateCurrentTrack(const MusicTrack &track);

    /// 更新播放进度
    void updateProgress(qint64 position, qint64 duration);

signals:
    void searchRequested(const QString &keyword);
    void playRequested(int trackIndex);
    void pauseRequested();
    void resumeRequested();
    void nextRequested();
    void prevRequested();
    void volumeChanged(int percent);
    void seekRequested(qint64 position);

private:
    void setupUi();

    QLineEdit *m_searchField;
    QListWidget *m_trackList;
    QPushButton *m_playPauseBtn;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;
    QSlider *m_progressSlider;
    QSlider *m_volumeSlider;
    QLabel *m_trackInfoLabel;
    QLabel *m_timeLabel;

    QList<MusicTrack> m_tracks;
    bool m_isPlaying;
    bool m_isDragging;
};

#endif // MUSICPLAYERWIDGET_H
