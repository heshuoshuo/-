#include "WeatherData.h"

namespace Weather {

// === CurrentWeather ===
QJsonObject CurrentWeather::toJson() const
{
    QJsonObject obj;
    obj["temperature"] = m_temperature;
    obj["feelsLike"] = m_feelsLike;
    obj["humidity"] = m_humidity;
    obj["windSpeed"] = m_windSpeed;
    obj["windDir"] = m_windDir;
    obj["description"] = m_description;
    obj["iconCode"] = m_iconCode;
    obj["cityName"] = m_cityName;
    obj["observationTime"] = m_observationTime.toString(Qt::ISODate);
    return obj;
}

CurrentWeather CurrentWeather::fromJson(const QJsonObject &obj)
{
    CurrentWeather data;
    data.m_temperature = obj["temperature"].toDouble();
    data.m_feelsLike = obj["feelsLike"].toDouble();
    data.m_humidity = obj["humidity"].toInt();
    data.m_windSpeed = obj["windSpeed"].toDouble();
    data.m_windDir = obj["windDir"].toString();
    data.m_description = obj["description"].toString();
    data.m_iconCode = obj["iconCode"].toString();
    data.m_cityName = obj["cityName"].toString();
    data.m_observationTime = QDateTime::fromString(obj["observationTime"].toString(), Qt::ISODate);
    return data;
}

// === HourlyForecast ===
QJsonObject HourlyForecast::toJson() const
{
    QJsonObject obj;
    obj["time"] = m_time.toString(Qt::ISODate);
    obj["temperature"] = m_temperature;
    obj["description"] = m_description;
    obj["iconCode"] = m_iconCode;
    obj["precipitation"] = m_precipitation;
    return obj;
}

HourlyForecast HourlyForecast::fromJson(const QJsonObject &obj)
{
    HourlyForecast data;
    data.m_time = QDateTime::fromString(obj["time"].toString(), Qt::ISODate);
    data.m_temperature = obj["temperature"].toDouble();
    data.m_description = obj["description"].toString();
    data.m_iconCode = obj["iconCode"].toString();
    data.m_precipitation = obj["precipitation"].toInt();
    return data;
}

// === DailyForecast ===
QJsonObject DailyForecast::toJson() const
{
    QJsonObject obj;
    obj["date"] = m_date.toString(Qt::ISODate);
    obj["tempHigh"] = m_tempHigh;
    obj["tempLow"] = m_tempLow;
    obj["description"] = m_description;
    obj["iconCode"] = m_iconCode;
    obj["sunrise"] = m_sunrise.toString("hh:mm");
    obj["sunset"] = m_sunset.toString("hh:mm");
    return obj;
}

DailyForecast DailyForecast::fromJson(const QJsonObject &obj)
{
    DailyForecast data;
    data.m_date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
    data.m_tempHigh = obj["tempHigh"].toDouble();
    data.m_tempLow = obj["tempLow"].toDouble();
    data.m_description = obj["description"].toString();
    data.m_iconCode = obj["iconCode"].toString();
    data.m_sunrise = QTime::fromString(obj["sunrise"].toString(), "hh:mm");
    data.m_sunset = QTime::fromString(obj["sunset"].toString(), "hh:mm");
    return data;
}

// === WeatherAlert ===
QJsonObject WeatherAlert::toJson() const
{
    QJsonObject obj;
    obj["title"] = m_title;
    obj["typeName"] = m_typeName;
    obj["level"] = m_level;
    obj["text"] = m_text;
    obj["pubTime"] = m_pubTime;
    return obj;
}

WeatherAlert WeatherAlert::fromJson(const QJsonObject &obj)
{
    WeatherAlert data;
    data.m_title = obj["title"].toString();
    data.m_typeName = obj["typeName"].toString();
    data.m_level = obj["level"].toString();
    data.m_text = obj["text"].toString();
    data.m_pubTime = obj["pubTime"].toString();
    return data;
}

// === MinutelyPrecip ===
QJsonObject MinutelyPrecip::toJson() const
{
    QJsonObject obj;
    obj["time"] = m_time.toString(Qt::ISODate);
    obj["precipitation"] = m_precipitation;
    obj["type"] = m_type;
    return obj;
}

MinutelyPrecip MinutelyPrecip::fromJson(const QJsonObject &obj)
{
    MinutelyPrecip data;
    data.m_time = QDateTime::fromString(obj["time"].toString(), Qt::ISODate);
    data.m_precipitation = obj["precipitation"].toDouble();
    data.m_type = obj["type"].toString();
    return data;
}

// === AirQuality ===
QJsonObject AirQuality::toJson() const
{
    QJsonObject obj;
    obj["aqi"] = m_aqi;
    obj["category"] = m_category;
    obj["primary"] = m_primary;
    obj["pm10"] = m_pm10;
    obj["pm2p5"] = m_pm2p5;
    obj["no2"] = m_no2;
    obj["so2"] = m_so2;
    obj["co"] = m_co;
    obj["o3"] = m_o3;
    obj["pubTime"] = m_pubTime;
    return obj;
}

AirQuality AirQuality::fromJson(const QJsonObject &obj)
{
    AirQuality data;
    data.m_aqi = obj["aqi"].toInt();
    data.m_category = obj["category"].toString();
    data.m_primary = obj["primary"].toString();
    data.m_pm10 = obj["pm10"].toInt();
    data.m_pm2p5 = obj["pm2p5"].toInt();
    data.m_no2 = obj["no2"].toInt();
    data.m_so2 = obj["so2"].toInt();
    data.m_co = obj["co"].toInt();
    data.m_o3 = obj["o3"].toInt();
    data.m_pubTime = obj["pubTime"].toString();
    return data;
}

} // namespace Weather
