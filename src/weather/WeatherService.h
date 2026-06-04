#ifndef WEATHERSERVICE_H
#define WEATHERSERVICE_H

#include <QObject>
#include <QList>
#include "WeatherData.h"

/**
 * @brief 天气服务抽象基类
 *
 * 定义天气查询的通用接口。
 * 子类实现具体的天气API调用（如和风天气、OpenWeatherMap等）。
 *
 * OOP知识点：纯虚函数定义接口，实现多态
 */
class WeatherService : public QObject
{
    Q_OBJECT

public:
    explicit WeatherService(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~WeatherService() {}

    // === 纯虚函数 ===

    /// @brief 查询当前天气，结果通过currentWeatherReady信号返回
    /// @param city 城市名称
    virtual void fetchCurrentWeather(const QString &city) = 0;

    /// @brief 查询24小时逐时预报，结果通过hourlyForecastReady信号返回
    /// @param city 城市名称
    virtual void fetchHourlyForecast(const QString &city) = 0;

    /// @brief 查询7天每日预报，结果通过dailyForecastReady信号返回
    /// @param city 城市名称
    virtual void fetchDailyForecast(const QString &city) = 0;

    /// @brief 查询天气预警信息，结果通过weatherAlertsReady信号返回
    /// @param city 城市名称
    virtual void fetchWeatherAlerts(const QString &city) = 0;

    /// @brief 查询未来2小时分钟级降水预报，结果通过minutelyPrecipReady信号返回
    /// @param city 城市名称
    virtual void fetchMinutelyPrecip(const QString &city) = 0;

    /// @brief 查询空气质量指数，结果通过airQualityReady信号返回
    /// @param city 城市名称
    virtual void fetchAirQuality(const QString &city) = 0;

    /// @brief 获取服务名称
    /// @return 服务商标识（如"QWeather"）
    virtual QString serviceName() const = 0;

signals:
    void currentWeatherReady(const Weather::CurrentWeather &data);
    void hourlyForecastReady(const QList<Weather::HourlyForecast> &data);
    void dailyForecastReady(const QList<Weather::DailyForecast> &data);
    void weatherAlertsReady(const QList<Weather::WeatherAlert> &data);
    void minutelyPrecipReady(const QList<Weather::MinutelyPrecip> &data);
    void airQualityReady(const Weather::AirQuality &data);
    void errorOccurred(const QString &error);
};

#endif // WEATHERSERVICE_H
