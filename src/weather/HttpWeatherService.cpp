#include "HttpWeatherService.h"
#include <QNetworkReply>

HttpWeatherService::HttpWeatherService(QObject *parent)
    : WeatherService(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
}

HttpWeatherService::~HttpWeatherService()
{
}

void HttpWeatherService::sendRequest(const QNetworkRequest &request,
                                     std::function<void(QNetworkReply*)> callback)
{
    QNetworkReply *reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [reply, callback]() {
        reply->deleteLater();
        callback(reply);
    });
}
