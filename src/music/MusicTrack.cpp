#include "MusicTrack.h"

MusicTrack::MusicTrack()
    : m_duration(0)
{
}

MusicTrack::MusicTrack(const QString &id, const QString &title, const QString &artist,
                       const QString &album, qint64 duration,
                       const QString &coverUrl, const QString &playUrl)
    : m_id(id), m_title(title), m_artist(artist), m_album(album)
    , m_duration(duration), m_coverUrl(coverUrl), m_playUrl(playUrl)
{
}

// === Getter实现 ===

QString MusicTrack::id() const { return m_id; }
QString MusicTrack::title() const { return m_title; }
QString MusicTrack::artist() const { return m_artist; }
QString MusicTrack::album() const { return m_album; }
qint64 MusicTrack::duration() const { return m_duration; }
QString MusicTrack::coverUrl() const { return m_coverUrl; }
QString MusicTrack::playUrl() const { return m_playUrl; }

// === Setter实现 ===

void MusicTrack::setId(const QString &id) { m_id = id; }
void MusicTrack::setTitle(const QString &title) { m_title = title; }
void MusicTrack::setArtist(const QString &artist) { m_artist = artist; }
void MusicTrack::setAlbum(const QString &album) { m_album = album; }
void MusicTrack::setDuration(qint64 duration) { m_duration = duration; }
void MusicTrack::setCoverUrl(const QString &coverUrl) { m_coverUrl = coverUrl; }
void MusicTrack::setPlayUrl(const QString &playUrl) { m_playUrl = playUrl; }

// === 序列化 ===

QJsonObject MusicTrack::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["title"] = m_title;
    obj["artist"] = m_artist;
    obj["album"] = m_album;
    obj["duration"] = m_duration;
    obj["coverUrl"] = m_coverUrl;
    obj["playUrl"] = m_playUrl;
    return obj;
}

MusicTrack MusicTrack::fromJson(const QJsonObject &obj)
{
    return MusicTrack(
        obj["id"].toString(),
        obj["title"].toString(),
        obj["artist"].toString(),
        obj["album"].toString(),
        obj["duration"].toVariant().toLongLong(),
        obj["coverUrl"].toString(),
        obj["playUrl"].toString()
    );
}

QString MusicTrack::formattedDuration() const
{
    int totalSec = m_duration / 1000;
    int min = totalSec / 60;
    int sec = totalSec % 60;
    return QString("%1:%2")
        .arg(min, 2, 10, QChar('0'))
        .arg(sec, 2, 10, QChar('0'));
}
