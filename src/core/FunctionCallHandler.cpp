#include "FunctionCallHandler.h"
#include "AIClient.h"
#include "MusicService.h"
#include "MusicPlayer.h"
#include "WeatherService.h"
#include "Logger.h"
#include <QJsonDocument>
#include <QJsonArray>

FunctionCallHandler::FunctionCallHandler(AIClient *aiClient, QObject *parent)
    : QObject(parent)
    , m_aiClient(aiClient)
    , m_musicService(nullptr)
    , m_musicPlayer(nullptr)
    , m_weatherService(nullptr)
    , m_pendingAutoPlay(false)
    , m_weatherDataSent(false)
{
}

void FunctionCallHandler::setMusicService(MusicService *service)
{
    m_musicService = service;
}

void FunctionCallHandler::setMusicPlayer(MusicPlayer *player)
{
    m_musicPlayer = player;
}

void FunctionCallHandler::setWeatherService(WeatherService *service)
{
    m_weatherService = service;
}

void FunctionCallHandler::handleCall(const QString &functionName,
                                     const QJsonObject &arguments,
                                     const QString &toolCallId)
{
    Logger::instance()->info("FunctionCallHandler",
        QString("收到函数调用: %1, toolCallId: %2").arg(functionName, toolCallId));

    // 保存tool_call状态
    m_pendingToolCallId = toolCallId;
    m_pendingFunctionName = functionName;

    if (functionName == "search_music") {
        // 音乐搜索：提取关键词，触发搜索
        QString keyword = arguments["keyword"].toString();
        m_pendingAutoPlay = arguments["auto_play"].toBool(false);
        if (!keyword.isEmpty()) {
            emit musicSearchRequested(keyword);
        } else {
            m_aiClient->sendToolResult(toolCallId, "{\"error\": \"缺少搜索关键词\"}");
            m_pendingToolCallId.clear();
        }
    } else if (functionName == "query_weather") {
        // 天气查询：提取城市名，初始化数据收集
        QString city = arguments["city"].toString();
        if (city.isEmpty()) {
            m_aiClient->sendToolResult(toolCallId, "{\"error\": \"请提供城市名称\"}");
            m_pendingToolCallId.clear();
            return;
        }
        // 初始化天气数据收集
        m_weatherDataSent = false;
        m_collectedCurrentWeather = Weather::CurrentWeather();
        m_collectedHourly.clear();
        m_collectedDaily.clear();
        m_collectedAirQuality = Weather::AirQuality();
        emit weatherRequested(city);
    } else {
        // 未知函数
        m_aiClient->sendToolResult(toolCallId, "{\"error\": \"未知函数: " + functionName + "\"}");
        m_pendingToolCallId.clear();
    }
}

void FunctionCallHandler::onMusicSearchCompleted(const QList<MusicTrack> &results)
{
    // 仅在Function Calling触发时处理
    if (m_pendingToolCallId.isEmpty() || m_pendingFunctionName != "search_music") {
        return;
    }

    // 构建搜索结果JSON回传给LLM
    QJsonArray tracks;
    for (int i = 0; i < results.size(); ++i) {
        QJsonObject track;
        track["index"] = i;
        track["title"] = results[i].title();
        track["artist"] = results[i].artist();
        track["album"] = results[i].album();
        tracks.append(track);
    }
    QJsonObject resultObj;
    resultObj["tracks"] = tracks;
    resultObj["count"] = results.size();
    QString resultStr = QString::fromUtf8(QJsonDocument(resultObj).toJson(QJsonDocument::Compact));

    m_aiClient->sendToolResult(m_pendingToolCallId, resultStr);
    m_pendingToolCallId.clear();
    m_pendingFunctionName.clear();

    // 自动播放第一首
    if (m_pendingAutoPlay && !results.isEmpty() && m_musicPlayer) {
        Logger::instance()->info("FunctionCallHandler", "自动播放第一首: " + results[0].title());
        m_musicPlayer->playAt(0);
    }
    m_pendingAutoPlay = false;
}

void FunctionCallHandler::onCurrentWeatherReady(const Weather::CurrentWeather &data)
{
    m_collectedCurrentWeather = data;
    trySendWeatherResult();
}

void FunctionCallHandler::onHourlyForecastReady(const QList<Weather::HourlyForecast> &data)
{
    m_collectedHourly = data;
    trySendWeatherResult();
}

void FunctionCallHandler::onDailyForecastReady(const QList<Weather::DailyForecast> &data)
{
    m_collectedDaily = data;
    trySendWeatherResult();
}

void FunctionCallHandler::onAirQualityReady(const Weather::AirQuality &data)
{
    m_collectedAirQuality = data;
    trySendWeatherResult();
}

void FunctionCallHandler::trySendWeatherResult()
{
    // 只在Function Calling触发且未发送过时才发送
    if (m_pendingToolCallId.isEmpty() || m_pendingFunctionName != "query_weather" || m_weatherDataSent) {
        return;
    }

    // 必须有当前天气数据才能发送
    if (m_collectedCurrentWeather.cityName().isEmpty()) {
        return;
    }

    m_weatherDataSent = true;

    // 构建完整的天气结果JSON
    QJsonObject resultObj;
    resultObj["city"] = m_collectedCurrentWeather.cityName();
    resultObj["condition"] = m_collectedCurrentWeather.description();
    resultObj["temperature"] = m_collectedCurrentWeather.temperature();
    resultObj["feelsLike"] = m_collectedCurrentWeather.feelsLike();
    resultObj["humidity"] = m_collectedCurrentWeather.humidity();
    resultObj["windDirection"] = m_collectedCurrentWeather.windDir();
    resultObj["windSpeed"] = m_collectedCurrentWeather.windSpeed();

    // 空气质量
    if (m_collectedAirQuality.aqi() > 0) {
        QJsonObject air;
        air["aqi"] = m_collectedAirQuality.aqi();
        air["category"] = m_collectedAirQuality.category();
        air["pm25"] = m_collectedAirQuality.pm2p5();
        air["pm10"] = m_collectedAirQuality.pm10();
        resultObj["airQuality"] = air;
    }

    // 24小时预报摘要
    if (!m_collectedHourly.isEmpty()) {
        QJsonArray hourly;
        for (int i = 0; i < qMin(8, m_collectedHourly.size()); ++i) {
            QJsonObject h;
            h["time"] = m_collectedHourly[i].time().toString("hh:mm");
            h["temp"] = m_collectedHourly[i].temperature();
            h["desc"] = m_collectedHourly[i].description();
            hourly.append(h);
        }
        resultObj["hourlyForecast"] = hourly;
    }

    // 7天预报摘要
    if (!m_collectedDaily.isEmpty()) {
        QJsonArray daily;
        for (const auto &d : m_collectedDaily) {
            QJsonObject day;
            day["date"] = d.date().toString("MM/dd");
            day["high"] = d.tempHigh();
            day["low"] = d.tempLow();
            day["desc"] = d.description();
            daily.append(day);
        }
        resultObj["dailyForecast"] = daily;
    }

    QString resultStr = QString::fromUtf8(QJsonDocument(resultObj).toJson(QJsonDocument::Compact));

    Logger::instance()->info("FunctionCallHandler",
        QString("发送完整天气数据给AI，大小: %1 字节").arg(resultStr.length()));

    m_aiClient->sendToolResult(m_pendingToolCallId, resultStr);
    m_pendingToolCallId.clear();
    m_pendingFunctionName.clear();
}
