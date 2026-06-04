#include "SuolMusicService.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrlQuery>

SuolMusicService::SuolMusicService(const QString &token, QObject *parent)
    : HttpMusicService(parent)
    , m_token(token)
{
}

void SuolMusicService::search(const QString &keyword, int limit)
{
    m_pendingResults.clear();
    m_pendingCount = 0;
    m_expectedCount = limit;

    // 并发发起limit个请求，每个请求获取一首歌
    for (int i = 1; i <= limit; ++i) {
        QUrl url("https://api.suol.cc/v1/yy_sq.php");
        QUrlQuery params;
        params.addQueryItem("msg", keyword);
        params.addQueryItem("n", QString::number(i));
        params.addQueryItem("type", "qq");
        params.addQueryItem("m_token", m_token);
        url.setQuery(params);

        QNetworkRequest request(url);
        request.setRawHeader("User-Agent",
            "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");

        sendGetRequest(request);
    }
}

void SuolMusicService::getPlayUrl(const QString &trackId)
{
    for (const auto &track : m_pendingResults) {
        if (track.id() == trackId) {
            emit playUrlReady(trackId, track.playUrl());
            return;
        }
    }
    emit errorOccurred("未找到歌曲: " + trackId);
}

QString SuolMusicService::serviceName() const
{
    return "QQ音乐";
}

bool SuolMusicService::parseReply(QNetworkReply *reply)
{
    m_pendingCount++;

    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        if (m_pendingCount >= m_expectedCount) {
            if (m_pendingResults.isEmpty())
                emit errorOccurred("响应解析失败");
            else
                emit searchCompleted(m_pendingResults);
        }
        return false;
    }

    QJsonObject root = doc.object();
    int code = root["code"].toInt(-1);
    if (code != 200) {
        Logger::instance()->warning("SuolMusicService",
            QString("单曲请求失败，错误码: %1").arg(code));
        if (m_pendingCount >= m_expectedCount) {
            if (m_pendingResults.isEmpty())
                emit errorOccurred(QString("搜索失败，错误码: %1").arg(code));
            else
                emit searchCompleted(m_pendingResults);
        }
        return false;
    }

    MusicTrack track;
    track.setId(QString::number(m_pendingCount));
    track.setTitle(root["name"].toString());
    track.setArtist(root["singer"].toString());
    track.setAlbum(root["quality"].toString());
    track.setCoverUrl(root["cover"].toString());
    track.setPlayUrl(root["url"].toString());
    track.setDuration(0);

    m_pendingResults.append(track);

    Logger::instance()->info("SuolMusicService",
        QString("获取到: %1 - %2 [%3]").arg(track.title(), track.artist(), track.album()));

    if (m_pendingCount >= m_expectedCount) {
        emit searchCompleted(m_pendingResults);
    }

    return true;
}
