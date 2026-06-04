#ifndef QWEATHERSERVICE_H
#define QWEATHERSERVICE_H

#include "HttpWeatherService.h"

/**
 * @brief 和风天气服务实现
 *
 * 通过和风天气API获取天气数据，支持GeoAPI定位和wttr.in备用方案。
 * 继承HttpWeatherService复用网络请求逻辑。
 *
 * OOP知识点：
 * - 继承：复用父类的HTTP网络能力
 * - 纯虚函数实现：实现所有fetch方法和serviceName()
 * - 封装：隐藏API地址和密钥管理细节
 */
class QWeatherService : public HttpWeatherService
{
    Q_OBJECT

public:
    explicit QWeatherService(QObject *parent = nullptr);

    void fetchCurrentWeather(const QString &city) override;
    void fetchHourlyForecast(const QString &city) override;
    void fetchDailyForecast(const QString &city) override;
    void fetchWeatherAlerts(const QString &city) override;
    void fetchMinutelyPrecip(const QString &city) override;
    void fetchAirQuality(const QString &city) override;
    QString serviceName() const override;

    void setApiKey(const QString &apiKey);

private:
    void geocodeAndFetch(const QString &city, const QString &type);
    void fetchWeather(const QString &locationId, const QString &type, const QString &cityName);
    void fetchWeatherByCityName(const QString &city, const QString &type);

    Weather::CurrentWeather parseCurrentWeather(const QJsonObject &root, const QString &cityName);
    QList<Weather::HourlyForecast> parseHourlyForecast(const QJsonObject &root);
    QList<Weather::DailyForecast> parseDailyForecast(const QJsonObject &root);
    QList<Weather::WeatherAlert> parseAlerts(const QJsonObject &root);
    QList<Weather::MinutelyPrecip> parseMinutely(const QJsonObject &root);
    Weather::AirQuality parseAirQuality(const QJsonObject &root);

    // wttr.in 备用解析器
    Weather::CurrentWeather parseWttrCurrent(const QJsonObject &root, const QString &cityName);
    QList<Weather::HourlyForecast> parseWttrHourly(const QJsonObject &root);
    QList<Weather::DailyForecast> parseWttrDaily(const QJsonObject &root);

    QString m_apiKey;
    QString m_baseUrl = "https://api.qweather.com";
};

#endif // QWEATHERSERVICE_H
