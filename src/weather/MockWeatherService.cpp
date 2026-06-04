#include "MockWeatherService.h"
#include "Logger.h"
#include <QTimer>

MockWeatherService::MockWeatherService(QObject *parent)
    : WeatherService(parent)
{
}

void MockWeatherService::fetchCurrentWeather(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询当前天气: %1").arg(city));

    QTimer::singleShot(300, this, [this, city]() {
        Weather::CurrentWeather data;
        data.setCityName(city);
        data.setTemperature(22.5);
        data.setFeelsLike(21.0);
        data.setHumidity(65);
        data.setWindSpeed(12.3);
        data.setWindDir("东南风");
        data.setDescription("多云");
        data.setIconCode("101");
        data.setObservationTime(QDateTime::currentDateTime());
        emit currentWeatherReady(data);
    });
}

void MockWeatherService::fetchHourlyForecast(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询逐时预报: %1").arg(city));

    QTimer::singleShot(300, this, [this, city]() {
        QList<Weather::HourlyForecast> list;
        for (int i = 0; i < 24; ++i) {
            Weather::HourlyForecast item;
            item.setTime(QDateTime::currentDateTime().addSecs(i * 3600));
            item.setTemperature(18.0 + (i % 12) * 0.8);
            item.setDescription(i < 6 || i > 18 ? "晴" : "多云");
            item.setIconCode(i < 6 || i > 18 ? "100" : "101");
            item.setPrecipitation(i > 12 && i < 16 ? 30 : 5);
            list.append(item);
        }
        emit hourlyForecastReady(list);
    });
}

void MockWeatherService::fetchDailyForecast(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询7天预报: %1").arg(city));

    QTimer::singleShot(300, this, [this]() {
        QList<Weather::DailyForecast> list;
        QStringList descs = {"晴", "多云", "阴", "小雨", "晴", "多云", "晴"};
        for (int i = 0; i < 7; ++i) {
            Weather::DailyForecast item;
            item.setDate(QDate::currentDate().addDays(i));
            item.setTempHigh(25.0 + i * 0.5);
            item.setTempLow(15.0 + i * 0.3);
            item.setDescription(descs[i]);
            item.setIconCode(QString::number(100 + i));
            item.setSunrise(QTime(6, 15));
            item.setSunset(QTime(19, 30));
            list.append(item);
        }
        emit dailyForecastReady(list);
    });
}

void MockWeatherService::fetchWeatherAlerts(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询天气预警: %1").arg(city));

    QTimer::singleShot(200, this, [this]() {
        emit weatherAlertsReady({});
    });
}

void MockWeatherService::fetchMinutelyPrecip(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询分钟降水: %1").arg(city));

    QTimer::singleShot(200, this, [this]() {
        QList<Weather::MinutelyPrecip> list;
        for (int i = 0; i < 120; ++i) {
            Weather::MinutelyPrecip item;
            item.setTime(QDateTime::currentDateTime().addSecs(i * 60));
            item.setPrecipitation(i > 30 && i < 60 ? 2.5 : 0.0);
            item.setType("rain");
            list.append(item);
        }
        emit minutelyPrecipReady(list);
    });
}

void MockWeatherService::fetchAirQuality(const QString &city)
{
    Logger::instance()->info("MockWeatherService",
        QString("模拟查询空气质量: %1").arg(city));

    QTimer::singleShot(200, this, [this]() {
        Weather::AirQuality data;
        data.setAqi(75);
        data.setCategory("良");
        data.setPrimary("PM2.5");
        data.setPm10(68);
        data.setPm2p5(55);
        data.setNo2(30);
        data.setSo2(8);
        data.setCo(0.8);
        data.setO3(120);
        data.setPubTime(QDateTime::currentDateTime().toString(Qt::ISODate));
        emit airQualityReady(data);
    });
}

QString MockWeatherService::serviceName() const
{
    return "模拟天气";
}
