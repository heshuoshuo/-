#include "MockMusicService.h"
#include "Logger.h"
#include <QTimer>

MockMusicService::MockMusicService(QObject *parent)
    : MusicService(parent)
{
    initMockData();
}

MockMusicService::~MockMusicService()
{
}

void MockMusicService::search(const QString &keyword, int limit)
{
    Logger::instance()->info("MockMusicService",
        QString("搜索音乐: %1 (模拟数据)").arg(keyword));

    // 模拟网络延迟
    QTimer::singleShot(500, this, [this, keyword, limit]() {
        QList<MusicTrack> results;

        for (const auto &track : m_mockTracks) {
            if (results.size() >= limit) break;

            // 简单关键词匹配
            if (keyword.isEmpty() ||
                track.title().contains(keyword, Qt::CaseInsensitive) ||
                track.artist().contains(keyword, Qt::CaseInsensitive)) {
                results.append(track);
            }
        }

        // 如果没有匹配结果，返回所有歌曲
        if (results.isEmpty()) {
            results = m_mockTracks.mid(0, limit);
        }

        emit searchCompleted(results);
    });
}

void MockMusicService::getPlayUrl(const QString &trackId)
{
    // 模拟获取播放地址
    QTimer::singleShot(200, this, [this, trackId]() {
        for (const auto &track : m_mockTracks) {
            if (track.id() == trackId) {
                emit playUrlReady(trackId, track.playUrl());
                return;
            }
        }
        emit errorOccurred("未找到歌曲: " + trackId);
    });
}

QString MockMusicService::serviceName() const
{
    return "本地模拟音乐";
}

void MockMusicService::initMockData()
{
    // 创建模拟歌曲数据
    struct MockSong {
        QString id, title, artist, album;
        qint64 duration;
    };

    QList<MockSong> songs = {
        {"001", "晴天", "周杰伦", "叶惠美", 269000},
        {"002", "稻香", "周杰伦", "魔杰座", 223000},
        {"003", "七里香", "周杰伦", "七里香", 299000},
        {"004", "夜曲", "周杰伦", "十一月的萧邦", 226000},
        {"005", "告白气球", "周杰伦", "周杰伦的床边故事", 215000},
        {"006", "起风了", "买辣椒也券", "起风了", 325000},
        {"007", "光年之外", "邓紫棋", "光年之外", 235000},
        {"008", "泡沫", "邓紫棋", "Xposed", 270000},
        {"009", "平凡之路", "朴树", "猎户星座", 262000},
        {"010", "成都", "赵雷", "无法长大", 328000},
        {"011", "南山南", "马頔", "南山南", 293000},
        {"012", "体面", "于文文", "体面", 251000},
        {"013", "演员", "薛之谦", "绅士", 274000},
        {"014", "认真的雪", "薛之谦", "薛之谦", 256000},
        {"015", "小幸运", "田馥甄", "小幸运", 293000},
    };

    for (const auto &song : songs) {
        MusicTrack track(song.id, song.title, song.artist, song.album,
                         song.duration, QString("mock://cover/%1").arg(song.id),
                         QString("mock://music/%1").arg(song.id));
        m_mockTracks.append(track);
    }

    Logger::instance()->info("MockMusicService",
        QString("已初始化 %1 首模拟歌曲").arg(m_mockTracks.size()));
}
