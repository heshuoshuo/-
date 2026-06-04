#include "WeatherServiceFactory.h"
#include "WeatherService.h"
#include "QWeatherService.h"
#include "Logger.h"

WeatherService* WeatherServiceFactory::createService(const QString &provider,
                                                      QObject *parent)
{
    Q_UNUSED(provider);

    // 当前只支持和风天气
    QWeatherService *service = new QWeatherService(parent);
    Logger::instance()->info("WeatherServiceFactory", "创建和风天气服务");

    return service;
}

QStringList WeatherServiceFactory::supportedProviders()
{
    return {"QWeather"};
}
