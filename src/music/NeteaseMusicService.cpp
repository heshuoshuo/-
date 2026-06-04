#include "NeteaseMusicService.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrlQuery>

NeteaseMusicService::NeteaseMusicService(QObject *parent)
    : MusicService(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &NeteaseMusicService::onSearchReply);
}

void NeteaseMusicService::search(const QString &keyword, int limit)
{
    QNetworkRequest request{QUrl("https://music.163.com/api/search/get")};
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent",
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setRawHeader("Referer", "https://music.163.com");

    QUrlQuery params;
    params.addQueryItem("s", keyword);
    params.addQueryItem("type", "1");
    params.addQueryItem("limit", QString::number(limit));
    params.addQueryItem("offset", "0");

    m_networkManager->post(request, params.toString(QUrl::FullyEncoded).toUtf8());
}

void NeteaseMusicService::getPlayUrl(const QString &trackId)
{
    QString url = QString("https://music.163.com/song/media/outer/url?id=%1.mp3")
                      .arg(trackId);
    emit playUrlReady(trackId, url);
}

QString NeteaseMusicService::serviceName() const
{
    return "网易云音乐";
}

void NeteaseMusicService::onSearchReply(QNetworkReply *reply)
{
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred("网络错误: " + reply->errorString());
        return;
    }

    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        emit errorOccurred("响应解析失败");
        return;
    }

    QJsonObject root = doc.object();
    int code = root["code"].toInt(-1);
    if (code != 200) {
        emit errorOccurred(QString("搜索失败，错误码: %1").arg(code));
        return;
    }

    QJsonObject result = root["result"].toObject();
    QJsonArray songs = result["songs"].toArray();

    QList<MusicTrack> tracks;
    for (int i = 0; i < songs.size(); ++i) {
        QJsonObject song = songs[i].toObject();
        MusicTrack track;

        track.setId(QString::number(song["id"].toInteger()));
        track.setTitle(song["name"].toString());
        track.setDuration(song["duration"].toInteger());

        // 歌手
        QJsonArray artists = song["artists"].toArray();
        if (artists.isEmpty()) artists = song["ar"].toArray();
        QStringList names;
        for (int j = 0; j < artists.size(); ++j) {
            names.append(artists[j].toObject()["name"].toString());
        }
        track.setArtist(names.isEmpty() ? "未知" : names.join(" / "));

        // 专辑
        QJsonObject album = song["album"].toObject();
        if (album.isEmpty()) album = song["al"].toObject();
        track.setAlbum(album["name"].toString());
        track.setCoverUrl(album["picUrl"].toString());

        // 播放外链
        track.setPlayUrl(QString("https://music.163.com/song/media/outer/url?id=%1.mp3")
                            .arg(track.id()));

        tracks.append(track);
    }

    Logger::instance()->info("NeteaseMusicService",
        QString("搜索完成，%1 首").arg(tracks.size()));

    emit searchCompleted(tracks);
}
