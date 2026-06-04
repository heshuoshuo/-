#include "GeoLocation.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>

GeoLocation::GeoLocation(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &GeoLocation::onReplyFinished);
}

void GeoLocation::locate()
{
    QNetworkRequest request{QUrl("http://ip-api.com/json/?lang=zh-CN")};
    m_networkManager->get(request);
    Logger::instance()->info("GeoLocation", "正在请求IP定位...");
}

void GeoLocation::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        QString error = "IP定位请求失败: " + reply->errorString();
        Logger::instance()->error("GeoLocation", error);
        emit locationError(error);
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject obj = doc.object();

    if (obj["status"].toString() == "success") {
        QString city = obj["city"].toString();
        Logger::instance()->info("GeoLocation", "定位成功: " + city);
        emit locationFound(city);
    } else {
        emit locationError("IP定位返回失败状态");
    }
}
