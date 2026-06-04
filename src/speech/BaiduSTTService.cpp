#include "BaiduSTTService.h"
#include "Logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

BaiduSTTService::BaiduSTTService(QObject *parent)
    : HttpSTTService(parent)
{
}

void BaiduSTTService::setToken(const QString &token)
{
    m_token = token;
}

QString BaiduSTTService::serviceName() const
{
    return "百度语音识别";
}

QUrl BaiduSTTService::buildApiUrl()
{
    return QUrl("https://vop.baidu.com/server_api");
}

QList<QPair<QByteArray, QByteArray>> BaiduSTTService::additionalHeaders() const
{
    QList<QPair<QByteArray, QByteArray>> headers;
    headers.append(qMakePair(QByteArray("Content-Type"), QByteArray("application/json")));
    return headers;
}

QString BaiduSTTService::parseResponse(const QByteArray &responseData)
{
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isNull()) {
        Logger::instance()->error("BaiduSTTService", "响应JSON解析失败");
        return QString();
    }

    QJsonObject root = doc.object();
    int errNo = root["err_no"].toInt(-1);
    if (errNo != 0) {
        Logger::instance()->error("BaiduSTTService",
            QString("识别失败，错误码: %1").arg(errNo));
        return QString();
    }

    QJsonArray results = root["result"].toArray();
    if (results.isEmpty()) {
        return QString();
    }

    return results[0].toString();
}
