#include "SuolSTTService.h"
#include "Logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrlQuery>

SuolSTTService::SuolSTTService(QObject *parent)
    : HttpSTTService(parent)
{
}

void SuolSTTService::setToken(const QString &token)
{
    m_token = token;
}

QString SuolSTTService::serviceName() const
{
    return "搜了语音识别";
}

QUrl SuolSTTService::buildApiUrl()
{
    return QUrl("https://api.suol.cc/v1/audio_text.php");
}

void SuolSTTService::sendAudioData(const QByteArray &audioData)
{
    if (m_token.trimmed().isEmpty()) {
        emit errorOccurred("请先在设置中填写语音识别STT Token");
        return;
    }

    HttpSTTService::sendAudioData(audioData);
}

QByteArray SuolSTTService::buildRequestBody(const QByteArray &audioData)
{
    QUrlQuery params;
    params.addQueryItem("m_token", m_token);
    params.addQueryItem("audio", QString(audioData.toBase64()));
    return params.toString(QUrl::FullyEncoded).toUtf8();
}

QList<QPair<QByteArray, QByteArray>> SuolSTTService::additionalHeaders() const
{
    QList<QPair<QByteArray, QByteArray>> headers;
    headers.append(qMakePair(QByteArray("Content-Type"),
                             QByteArray("application/x-www-form-urlencoded")));
    return headers;
}

QString SuolSTTService::parseResponse(const QByteArray &responseData)
{
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isNull()) {
        Logger::instance()->error("SuolSTTService", "响应JSON解析失败");
        return QString();
    }

    QJsonObject root = doc.object();
    int code = root["code"].toInt(-1);
    if (code != 200) {
        Logger::instance()->error("SuolSTTService",
            QString("识别失败，code: %1，msg: %2")
            .arg(code).arg(root["msg"].toString()));
        return QString();
    }

    QString text = root["text"].toString();
    if (text.isEmpty()) {
        Logger::instance()->warning("SuolSTTService", "识别结果为空");
        return QString();
    }

    Logger::instance()->info("SuolSTTService", "识别成功");
    return text;
}
