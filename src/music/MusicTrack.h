#ifndef MUSICTRACK_H
#define MUSICTRACK_H

#include <QString>
#include <QJsonObject>
#include <QList>

/**
 * @brief 音乐曲目数据模型
 *
 * 存储单首歌曲的元数据信息，采用封装设计。
 * 数据成员为私有，通过getter/setter访问，保证数据一致性。
 * 支持JSON序列化和反序列化。
 *
 * OOP知识点：
 * - 封装：私有数据成员+公共访问接口
 * - 数据隐藏：外部无法直接修改内部状态
 */
class MusicTrack
{
public:
    MusicTrack();
    MusicTrack(const QString &id, const QString &title, const QString &artist,
               const QString &album, qint64 duration,
               const QString &coverUrl, const QString &playUrl);

    // === Getter方法 ===
    QString id() const;
    QString title() const;
    QString artist() const;
    QString album() const;
    qint64 duration() const;
    QString coverUrl() const;
    QString playUrl() const;

    // === Setter方法 ===
    void setId(const QString &id);
    void setTitle(const QString &title);
    void setArtist(const QString &artist);
    void setAlbum(const QString &album);
    void setDuration(qint64 duration);
    void setCoverUrl(const QString &coverUrl);
    void setPlayUrl(const QString &playUrl);

    /// 序列化为JSON对象
    QJsonObject toJson() const;

    /// 从JSON对象反序列化
    static MusicTrack fromJson(const QJsonObject &obj);

    /// 格式化时长为 mm:ss
    QString formattedDuration() const;

private:
    QString m_id;          ///< 歌曲ID
    QString m_title;       ///< 歌曲名
    QString m_artist;      ///< 艺术家
    QString m_album;       ///< 专辑名
    qint64 m_duration;     ///< 时长(毫秒)
    QString m_coverUrl;    ///< 封面图片URL
    QString m_playUrl;     ///< 播放地址
};

/// 音乐曲目列表类型
using MusicTrackList = QList<MusicTrack>;

#endif // MUSICTRACK_H
