#include "HttpMusicService.h"
#include "Logger.h"
#include <QNetworkReply>

HttpMusicService::HttpMusicService(QObject *parent)
    : MusicService(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &HttpMusicService::onReplyFinished);
}

void HttpMusicService::sendGetRequest(const QNetworkRequest &request)
{
    m_networkManager->get(request);
}

void HttpMusicService::sendPostRequest(const QNetworkRequest &request,
                                       const QByteArray &data)
{
    m_networkManager->post(request, data);
}

void HttpMusicService::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        Logger::instance()->error("HttpMusicService",
            "网络请求失败: " + reply->errorString());
        emit errorOccurred("网络错误: " + reply->errorString());
        return;
    }

    if (!parseReply(reply)) {
        Logger::instance()->warning("HttpMusicService", "响应解析失败");
    }
}
