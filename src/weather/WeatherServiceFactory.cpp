#include "WeatherServiceFactory.h"
#include "WeatherService.h"
#include "QWeatherService.h"
#include "MockWeatherService.h"
#include "Logger.h"

WeatherService* WeatherServiceFactory::createService(const QString &provider,
                                                      QObject *parent)
{
    WeatherService *service = nullptr;

    if (provider == "Mock") {
        service = new MockWeatherService(parent);
        Logger::instance()->info("WeatherServiceFactory", "创建模拟天气服务");
    } else {
        // 默认使用和风天气
        service = new QWeatherService(parent);
        Logger::instance()->info("WeatherServiceFactory", "创建和风天气服务");
    }

    return service;
}

QStringList WeatherServiceFactory::supportedProviders()
{
    return {"QWeather", "Mock"};
}
