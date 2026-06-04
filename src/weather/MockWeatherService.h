#ifndef MOCKWEATHERSERVICE_H
#define MOCKWEATHERSERVICE_H

#include "WeatherService.h"

/**
 * @brief 模拟天气服务实现
 *
 * 提供预设的天气数据，用于UI开发和功能测试。
 * 不需要网络连接和API密钥。
 *
 * OOP知识点：
 * - 继承重写：实现纯虚函数
 * - 多态：可替代真实天气服务使用
 */
class MockWeatherService : public WeatherService
{
    Q_OBJECT

public:
    explicit MockWeatherService(QObject *parent = nullptr);

    void fetchCurrentWeather(const QString &city) override;
    void fetchHourlyForecast(const QString &city) override;
    void fetchDailyForecast(const QString &city) override;
    void fetchWeatherAlerts(const QString &city) override;
    void fetchMinutelyPrecip(const QString &city) override;
    void fetchAirQuality(const QString &city) override;
    QString serviceName() const override;
};

#endif // MOCKWEATHERSERVICE_H
