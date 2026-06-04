#include "QWeatherService.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrlQuery>

QWeatherService::QWeatherService(QObject *parent)
    : WeatherService(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
}

QWeatherService::~QWeatherService()
{
}

void QWeatherService::setApiKey(const QString &apiKey)
{
    m_apiKey = apiKey;
}

QString QWeatherService::serviceName() const
{
    return "和风天气";
}

void QWeatherService::fetchCurrentWeather(const QString &city)
{
    geocodeAndFetch(city, "now");
}

void QWeatherService::fetchHourlyForecast(const QString &city)
{
    geocodeAndFetch(city, "24h");
}

void QWeatherService::fetchDailyForecast(const QString &city)
{
    geocodeAndFetch(city, "7d");
}

void QWeatherService::fetchWeatherAlerts(const QString &city)
{
    geocodeAndFetch(city, "alert");
}

void QWeatherService::fetchMinutelyPrecip(const QString &city)
{
    geocodeAndFetch(city, "minutely");
}

void QWeatherService::fetchAirQuality(const QString &city)
{
    geocodeAndFetch(city, "air");
}

void QWeatherService::geocodeAndFetch(const QString &city, const QString &type)
{
    if (m_apiKey.isEmpty()) {
        emit errorOccurred("天气API密钥未设置，请在设置中配置");
        return;
    }

    // 两级查找策略：先通过GeoAPI将城市名转为locationId，再用locationId查询天气
    // 若GeoAPI失败则降级到wttr.in备用方案
    QUrl url("https://geoapi.qweather.com/v2/city/lookup");
    QUrlQuery query;
    query.addQueryItem("location", city);
    query.addQueryItem("key", m_apiKey);
    query.addQueryItem("lang", "zh");
    url.setQuery(query);

    QNetworkRequest request(url);
    QNetworkReply *reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, city, type]() {
        reply->deleteLater();

        // 读取响应
        QByteArray data = reply->readAll();

        if (reply->error() != QNetworkReply::NoError) {
            Logger::instance()->info("QWeatherService",
                QString("GeoAPI失败(%1)，使用备用方案").arg(reply->errorString()));
            fetchWeatherByCityName(city, type);
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonObject root = doc.object();
        int code = root["code"].toInt(-1);

        if (code != 200) {
            Logger::instance()->info("QWeatherService",
                QString("GeoAPI返回码%1，使用备用方案").arg(code));
            fetchWeatherByCityName(city, type);
            return;
        }

        QJsonArray locations = root["location"].toArray();
        if (locations.isEmpty()) {
            Logger::instance()->info("QWeatherService",
                "GeoAPI未找到城市，使用备用方案");
            fetchWeatherByCityName(city, type);
            return;
        }

        QString locationId = locations[0].toObject()["id"].toString();
        Logger::instance()->info("QWeatherService",
            QString("城市%1 -> ID:%2").arg(city, locationId));
        fetchWeather(locationId, type, city);
    });
}

void QWeatherService::fetchWeather(const QString &locationId, const QString &type, const QString &cityName)
{
    QString endpoint;
    if (type == "now") endpoint = "/v7/weather/now";
    else if (type == "24h") endpoint = "/v7/weather/24h";
    else if (type == "7d") endpoint = "/v7/weather/7d";
    else if (type == "alert") endpoint = "/v7/warning/now";
    else if (type == "minutely") endpoint = "/v7/minutely/5m";
    else if (type == "air") endpoint = "/v7/air/now";

    QUrl url(m_baseUrl + endpoint);
    QUrlQuery query;
    query.addQueryItem("location", locationId);
    query.addQueryItem("key", m_apiKey);
    query.addQueryItem("lang", "zh");
    url.setQuery(query);

    QNetworkRequest request(url);
    QNetworkReply *reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, type, cityName]() {
        reply->deleteLater();

        QByteArray data = reply->readAll();

        if (reply->error() != QNetworkReply::NoError) {
            Logger::instance()->info("QWeatherService",
                QString("天气API失败(%1)，使用备用方案").arg(reply->errorString()));
            fetchWeatherByCityName(cityName, type);
            return;
        }

        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonObject root = doc.object();
        int code = root["code"].toInt(-1);

        if (code != 200) {
            Logger::instance()->info("QWeatherService",
                QString("天气API返回码%1，使用备用方案").arg(code));
            fetchWeatherByCityName(cityName, type);
            return;
        }

        // 成功，解析数据
        if (type == "now") {
            emit currentWeatherReady(parseCurrentWeather(root, cityName));
        } else if (type == "24h") {
            emit hourlyForecastReady(parseHourlyForecast(root));
        } else if (type == "7d") {
            emit dailyForecastReady(parseDailyForecast(root));
        } else if (type == "alert") {
            emit weatherAlertsReady(parseAlerts(root));
        } else if (type == "minutely") {
            emit minutelyPrecipReady(parseMinutely(root));
        } else if (type == "air") {
            emit airQualityReady(parseAirQuality(root));
        }
    });
}

void QWeatherService::fetchWeatherByCityName(const QString &city, const QString &type)
{
    QUrl url("https://wttr.in/" + city + "?format=j1&lang=zh");
    QNetworkRequest request(url);
    request.setRawHeader("User-Agent", "curl/7.64.1");
    QNetworkReply *reply = m_networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, city, type]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit errorOccurred("天气查询失败: " + reply->errorString());
            return;
        }

        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull()) {
            emit errorOccurred("天气数据解析失败");
            return;
        }

        QJsonObject root = doc.object();

        if (type == "now") {
            emit currentWeatherReady(parseWttrCurrent(root, city));
        } else if (type == "24h") {
            emit hourlyForecastReady(parseWttrHourly(root));
        } else if (type == "7d") {
            emit dailyForecastReady(parseWttrDaily(root));
        } else if (type == "air") {
            Weather::AirQuality empty;
            empty.setCategory("暂无数据");
            emit airQualityReady(empty);
        } else if (type == "alert") {
            emit weatherAlertsReady({});
        } else if (type == "minutely") {
            emit minutelyPrecipReady({});
        }
    });
}

// === 和风天气解析器 ===

Weather::CurrentWeather QWeatherService::parseCurrentWeather(const QJsonObject &root, const QString &cityName)
{
    Weather::CurrentWeather data;
    QJsonObject now = root["now"].toObject();
    data.setTemperature(now["temp"].toString().toDouble());
    data.setFeelsLike(now["feelsLike"].toString().toDouble());
    data.setHumidity(now["humidity"].toString().toInt());
    data.setWindSpeed(now["windSpeed"].toString().toDouble());
    data.setWindDir(now["windDir"].toString());
    data.setDescription(now["text"].toString());
    data.setIconCode(now["icon"].toString());
    data.setCityName(cityName);
    data.setObservationTime(QDateTime::fromString(now["obsTime"].toString(), Qt::ISODate));
    return data;
}

QList<Weather::HourlyForecast> QWeatherService::parseHourlyForecast(const QJsonObject &root)
{
    QList<Weather::HourlyForecast> list;
    QJsonArray hours = root["hourly"].toArray();
    for (const auto &val : hours) {
        QJsonObject obj = val.toObject();
        Weather::HourlyForecast item;
        item.setTime(QDateTime::fromString(obj["fxTime"].toString(), Qt::ISODate));
        item.setTemperature(obj["temp"].toString().toDouble());
        item.setDescription(obj["text"].toString());
        item.setIconCode(obj["icon"].toString());
        item.setPrecipitation(obj["pop"].toString().toInt());
        list.append(item);
    }
    return list;
}

QList<Weather::DailyForecast> QWeatherService::parseDailyForecast(const QJsonObject &root)
{
    QList<Weather::DailyForecast> list;
    QJsonArray days = root["daily"].toArray();
    for (const auto &val : days) {
        QJsonObject obj = val.toObject();
        Weather::DailyForecast item;
        item.setDate(QDate::fromString(obj["fxDate"].toString(), Qt::ISODate));
        item.setTempHigh(obj["tempMax"].toString().toDouble());
        item.setTempLow(obj["tempMin"].toString().toDouble());
        item.setDescription(obj["textDay"].toString());
        item.setIconCode(obj["iconDay"].toString());
        item.setSunrise(QTime::fromString(obj["sunrise"].toString(), "hh:mm"));
        item.setSunset(QTime::fromString(obj["sunset"].toString(), "hh:mm"));
        list.append(item);
    }
    return list;
}

QList<Weather::WeatherAlert> QWeatherService::parseAlerts(const QJsonObject &root)
{
    QList<Weather::WeatherAlert> list;
    QJsonArray warns = root["warning"].toArray();
    for (const auto &val : warns) {
        QJsonObject obj = val.toObject();
        Weather::WeatherAlert item;
        item.setTitle(obj["title"].toString());
        item.setTypeName(obj["typeName"].toString());
        item.setLevel(obj["level"].toString());
        item.setText(obj["text"].toString());
        item.setPubTime(obj["pubTime"].toString());
        list.append(item);
    }
    return list;
}

QList<Weather::MinutelyPrecip> QWeatherService::parseMinutely(const QJsonObject &root)
{
    QList<Weather::MinutelyPrecip> list;
    QJsonArray minutes = root["minutely"].toArray();
    for (const auto &val : minutes) {
        QJsonObject obj = val.toObject();
        Weather::MinutelyPrecip item;
        item.setTime(QDateTime::fromString(obj["fxTime"].toString(), Qt::ISODate));
        item.setPrecipitation(obj["precip"].toString().toDouble());
        item.setType(obj["type"].toString());
        list.append(item);
    }
    return list;
}

Weather::AirQuality QWeatherService::parseAirQuality(const QJsonObject &root)
{
    Weather::AirQuality data;
    QJsonObject now = root["now"].toObject();
    data.setAqi(now["aqi"].toString().toInt());
    data.setCategory(now["category"].toString());
    data.setPrimary(now["primary"].toString());
    data.setPm10(now["pm10"].toString().toInt());
    data.setPm2p5(now["pm2p5"].toString().toInt());
    data.setNo2(now["no2"].toString().toInt());
    data.setSo2(now["so2"].toString().toInt());
    data.setCo(now["co"].toString().toDouble());
    data.setO3(now["o3"].toString().toInt());
    data.setPubTime(now["pubTime"].toString());
    return data;
}

// === wttr.in 备用解析器 ===

Weather::CurrentWeather QWeatherService::parseWttrCurrent(const QJsonObject &root, const QString &cityName)
{
    Weather::CurrentWeather data;
    QJsonArray current = root["current_condition"].toArray();
    if (current.isEmpty()) return data;

    QJsonObject cur = current[0].toObject();
    data.setTemperature(cur["temp_C"].toString().toDouble());
    data.setFeelsLike(cur["FeelsLikeC"].toString().toDouble());
    data.setHumidity(cur["humidity"].toString().toInt());
    data.setWindSpeed(cur["windspeedKmph"].toString().toDouble());
    data.setWindDir(cur["winddir16Point"].toString());
    data.setCityName(cityName);

    QJsonArray lang = cur["lang_zh"].toArray();
    if (!lang.isEmpty()) {
        data.setDescription(lang[0].toObject()["value"].toString());
    }
    if (data.description().isEmpty()) {
        QJsonArray desc = cur["weatherDesc"].toArray();
        if (!desc.isEmpty()) data.setDescription(desc[0].toObject()["value"].toString());
    }
    return data;
}

QList<Weather::HourlyForecast> QWeatherService::parseWttrHourly(const QJsonObject &root)
{
    QList<Weather::HourlyForecast> list;
    QJsonArray weather = root["weather"].toArray();
    if (weather.isEmpty()) return list;

    for (const auto &dayVal : weather) {
        QJsonObject day = dayVal.toObject();
        QDate date = QDate::fromString(day["date"].toString(), Qt::ISODate);
        QJsonArray hourly = day["hourly"].toArray();

        for (const auto &hVal : hourly) {
            QJsonObject h = hVal.toObject();
            Weather::HourlyForecast item;

            int timeInt = h["time"].toString().toInt() / 100;
            item.setTime(QDateTime(date, QTime(timeInt, 0)));
            item.setTemperature(h["tempC"].toString().toDouble());
            item.setPrecipitation(h["chanceofrain"].toString().toInt());

            QJsonArray lang = h["lang_zh"].toArray();
            if (!lang.isEmpty()) {
                item.setDescription(lang[0].toObject()["value"].toString());
            }
            if (item.description().isEmpty()) {
                QJsonArray desc = h["weatherDesc"].toArray();
                if (!desc.isEmpty()) item.setDescription(desc[0].toObject()["value"].toString());
            }
            list.append(item);
        }
    }
    return list;
}

QList<Weather::DailyForecast> QWeatherService::parseWttrDaily(const QJsonObject &root)
{
    QList<Weather::DailyForecast> list;
    QJsonArray weather = root["weather"].toArray();

    for (const auto &dayVal : weather) {
        QJsonObject day = dayVal.toObject();
        Weather::DailyForecast item;
        item.setDate(QDate::fromString(day["date"].toString(), Qt::ISODate));
        item.setTempHigh(day["maxtempC"].toString().toDouble());
        item.setTempLow(day["mintempC"].toString().toDouble());

        QJsonArray astronomy = day["astronomy"].toArray();
        if (!astronomy.isEmpty()) {
            QJsonObject astro = astronomy[0].toObject();
            QString sunrise = astro["sunrise"].toString().trimmed();
            QString sunset = astro["sunset"].toString().trimmed();
            item.setSunrise(QTime::fromString(sunrise, "hh:mm AP"));
            item.setSunset(QTime::fromString(sunset, "hh:mm AP"));
        }

        QJsonArray hourly = day["hourly"].toArray();
        if (!hourly.isEmpty()) {
            QJsonObject noon = hourly[hourly.size() / 2].toObject();
            QJsonArray lang = noon["lang_zh"].toArray();
            if (!lang.isEmpty()) {
                item.setDescription(lang[0].toObject()["value"].toString());
            }
            if (item.description().isEmpty()) {
                QJsonArray desc = noon["weatherDesc"].toArray();
                if (!desc.isEmpty()) item.setDescription(desc[0].toObject()["value"].toString());
            }
        }
        list.append(item);
    }
    return list;
}
