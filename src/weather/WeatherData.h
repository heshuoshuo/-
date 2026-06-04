#ifndef WEATHERDATA_H
#define WEATHERDATA_H

#include <QString>
#include <QList>
#include <QJsonObject>
#include <QDateTime>

/**
 * @brief 天气数据模型
 *
 * 定义当前天气、小时预报、每日预报的数据结构。
 * 支持JSON序列化和反序列化。
 */
namespace Weather {

/// 当前天气数据
class CurrentWeather {
public:
    CurrentWeather() = default;

    double temperature() const { return m_temperature; }
    void setTemperature(double v) { m_temperature = v; }

    double feelsLike() const { return m_feelsLike; }
    void setFeelsLike(double v) { m_feelsLike = v; }

    int humidity() const { return m_humidity; }
    void setHumidity(int v) { m_humidity = v; }

    double windSpeed() const { return m_windSpeed; }
    void setWindSpeed(double v) { m_windSpeed = v; }

    QString windDir() const { return m_windDir; }
    void setWindDir(const QString &v) { m_windDir = v; }

    QString description() const { return m_description; }
    void setDescription(const QString &v) { m_description = v; }

    QString iconCode() const { return m_iconCode; }
    void setIconCode(const QString &v) { m_iconCode = v; }

    QString cityName() const { return m_cityName; }
    void setCityName(const QString &v) { m_cityName = v; }

    QDateTime observationTime() const { return m_observationTime; }
    void setObservationTime(const QDateTime &v) { m_observationTime = v; }

    QJsonObject toJson() const;
    static CurrentWeather fromJson(const QJsonObject &obj);

private:
    double m_temperature = 0;
    double m_feelsLike = 0;
    int m_humidity = 0;
    double m_windSpeed = 0;
    QString m_windDir;
    QString m_description;
    QString m_iconCode;
    QString m_cityName;
    QDateTime m_observationTime;
};

/// 小时预报数据
class HourlyForecast {
public:
    HourlyForecast() = default;

    QDateTime time() const { return m_time; }
    void setTime(const QDateTime &v) { m_time = v; }

    double temperature() const { return m_temperature; }
    void setTemperature(double v) { m_temperature = v; }

    QString description() const { return m_description; }
    void setDescription(const QString &v) { m_description = v; }

    QString iconCode() const { return m_iconCode; }
    void setIconCode(const QString &v) { m_iconCode = v; }

    int precipitation() const { return m_precipitation; }
    void setPrecipitation(int v) { m_precipitation = v; }

    QJsonObject toJson() const;
    static HourlyForecast fromJson(const QJsonObject &obj);

private:
    QDateTime m_time;
    double m_temperature = 0;
    QString m_description;
    QString m_iconCode;
    int m_precipitation = 0;
};

/// 每日预报数据
class DailyForecast {
public:
    DailyForecast() = default;

    QDate date() const { return m_date; }
    void setDate(const QDate &v) { m_date = v; }

    double tempHigh() const { return m_tempHigh; }
    void setTempHigh(double v) { m_tempHigh = v; }

    double tempLow() const { return m_tempLow; }
    void setTempLow(double v) { m_tempLow = v; }

    QString description() const { return m_description; }
    void setDescription(const QString &v) { m_description = v; }

    QString iconCode() const { return m_iconCode; }
    void setIconCode(const QString &v) { m_iconCode = v; }

    QTime sunrise() const { return m_sunrise; }
    void setSunrise(const QTime &v) { m_sunrise = v; }

    QTime sunset() const { return m_sunset; }
    void setSunset(const QTime &v) { m_sunset = v; }

    QJsonObject toJson() const;
    static DailyForecast fromJson(const QJsonObject &obj);

private:
    QDate m_date;
    double m_tempHigh = 0;
    double m_tempLow = 0;
    QString m_description;
    QString m_iconCode;
    QTime m_sunrise;
    QTime m_sunset;
};

/// 天气预警
class WeatherAlert {
public:
    WeatherAlert() = default;

    QString title() const { return m_title; }
    void setTitle(const QString &v) { m_title = v; }

    QString typeName() const { return m_typeName; }
    void setTypeName(const QString &v) { m_typeName = v; }

    QString level() const { return m_level; }
    void setLevel(const QString &v) { m_level = v; }

    QString text() const { return m_text; }
    void setText(const QString &v) { m_text = v; }

    QString pubTime() const { return m_pubTime; }
    void setPubTime(const QString &v) { m_pubTime = v; }

    QJsonObject toJson() const;
    static WeatherAlert fromJson(const QJsonObject &obj);

private:
    QString m_title;
    QString m_typeName;
    QString m_level;
    QString m_text;
    QString m_pubTime;
};

/// 分钟降水（5分钟间隔）
class MinutelyPrecip {
public:
    MinutelyPrecip() = default;

    QDateTime time() const { return m_time; }
    void setTime(const QDateTime &v) { m_time = v; }

    double precipitation() const { return m_precipitation; }
    void setPrecipitation(double v) { m_precipitation = v; }

    QString type() const { return m_type; }
    void setType(const QString &v) { m_type = v; }

    QJsonObject toJson() const;
    static MinutelyPrecip fromJson(const QJsonObject &obj);

private:
    QDateTime m_time;
    double m_precipitation = 0;
    QString m_type;
};

/// 空气质量
class AirQuality {
public:
    AirQuality() = default;

    int aqi() const { return m_aqi; }
    void setAqi(int v) { m_aqi = v; }

    QString category() const { return m_category; }
    void setCategory(const QString &v) { m_category = v; }

    QString primary() const { return m_primary; }
    void setPrimary(const QString &v) { m_primary = v; }

    int pm10() const { return m_pm10; }
    void setPm10(int v) { m_pm10 = v; }

    int pm2p5() const { return m_pm2p5; }
    void setPm2p5(int v) { m_pm2p5 = v; }

    int no2() const { return m_no2; }
    void setNo2(int v) { m_no2 = v; }

    int so2() const { return m_so2; }
    void setSo2(int v) { m_so2 = v; }

    int co() const { return m_co; }
    void setCo(int v) { m_co = v; }

    int o3() const { return m_o3; }
    void setO3(int v) { m_o3 = v; }

    QString pubTime() const { return m_pubTime; }
    void setPubTime(const QString &v) { m_pubTime = v; }

    QJsonObject toJson() const;
    static AirQuality fromJson(const QJsonObject &obj);

private:
    int m_aqi = 0;
    QString m_category;
    QString m_primary;
    int m_pm10 = 0;
    int m_pm2p5 = 0;
    int m_no2 = 0;
    int m_so2 = 0;
    int m_co = 0;
    int m_o3 = 0;
    QString m_pubTime;
};

} // namespace Weather

#endif // WEATHERDATA_H
