#include "NetworkHelper.h"
#include "Logger.h"

NetworkHelper::NetworkHelper(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &NetworkHelper::onReplyFinished);
}

void NetworkHelper::setTimeout(int msec)
{
    m_timeoutMsec = msec;
}

void NetworkHelper::setMaxRetries(int retries)
{
    m_maxRetries = retries;
}

void NetworkHelper::get(const QNetworkRequest &request)
{
    QNetworkReply *reply = m_networkManager->get(request);

    RequestInfo info;
    info.request = request;
    info.retryCount = 0;
    m_pendingRequests[reply] = info;

    setupTimeout(reply);
}

void NetworkHelper::post(const QNetworkRequest &request, const QJsonDocument &json)
{
    post(request, json.toJson(QJsonDocument::Compact));
}

void NetworkHelper::post(const QNetworkRequest &request, const QByteArray &data)
{
    QNetworkReply *reply = m_networkManager->post(request, data);

    RequestInfo info;
    info.request = request;
    info.postData = data;
    info.retryCount = 0;
    m_pendingRequests[reply] = info;

    setupTimeout(reply);
}

QNetworkRequest NetworkHelper::createRequest(const QString &url, const QString &bearerToken)
{
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    if (!bearerToken.isEmpty()) {
        request.setRawHeader("Authorization", ("Bearer " + bearerToken).toUtf8());
    }

    return request;
}

void NetworkHelper::onReplyFinished(QNetworkReply *reply)
{
    // 清理定时器
    if (m_timers.contains(reply)) {
        m_timers[reply]->stop();
        m_timers[reply]->deleteLater();
        m_timers.remove(reply);
    }

    if (reply->error() == QNetworkReply::NoError) {
        m_pendingRequests.remove(reply);
        emit requestCompleted(reply);
        reply->deleteLater();
    } else {
        int httpCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        retryOrFail(reply, reply->errorString());
    }
}

void NetworkHelper::onTimeout(QNetworkReply *reply)
{
    if (m_pendingRequests.contains(reply)) {
        reply->abort();
        retryOrFail(reply, "请求超时");
    }
}

void NetworkHelper::setupTimeout(QNetworkReply *reply)
{
    QTimer *timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, [this, reply]() { onTimeout(reply); });
    timer->start(m_timeoutMsec);
    m_timers[reply] = timer;
}

void NetworkHelper::retryOrFail(QNetworkReply *reply, const QString &error)
{
    if (!m_pendingRequests.contains(reply)) return;

    RequestInfo &info = m_pendingRequests[reply];

    if (info.retryCount < m_maxRetries) {
        info.retryCount++;
        Logger::instance()->warning("Network",
            QString("请求失败，正在重试 (%1/%2): %3")
                .arg(info.retryCount).arg(m_maxRetries).arg(error));

        // 重新发送请求
        QNetworkReply *newReply;
        if (info.postData.isEmpty()) {
            newReply = m_networkManager->get(info.request);
        } else {
            newReply = m_networkManager->post(info.request, info.postData);
        }

        m_pendingRequests[newReply] = info;
        m_pendingRequests.remove(reply);
        setupTimeout(newReply);
        reply->deleteLater();
    } else {
        int httpCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        m_pendingRequests.remove(reply);
        emit requestFailed(error, httpCode);
        reply->deleteLater();
    }
}
