#ifndef FUNCTIONCALLHANDLER_H
#define FUNCTIONCALLHANDLER_H

#include <QObject>
#include <QJsonObject>
#include <QList>
#include "WeatherData.h"
#include "MusicTrack.h"

class AIClient;
class MusicService;
class MusicPlayer;
class WeatherService;

/**
 * @brief Function Calling 处理器
 *
 * 处理AI模型发起的函数调用请求（如搜索音乐、查询天气）。
 * 从DigitalHuman中提取，遵循单一职责原则。
 *
 * OOP知识点：
 * - 单一职责：只处理Function Calling协议和数据收集
 * - 组合：持有各服务的引用（has-a关系）
 * - 信号槽：通过信号通知调用结果
 */
class FunctionCallHandler : public QObject
{
    Q_OBJECT

public:
    explicit FunctionCallHandler(AIClient *aiClient, QObject *parent = nullptr);

    /// 设置音乐服务引用
    void setMusicService(MusicService *service);

    /// 设置音乐播放器引用
    void setMusicPlayer(MusicPlayer *player);

    /// 设置天气服务引用
    void setWeatherService(WeatherService *service);

    /// 处理函数调用请求
    /// @param functionName 函数名（如"search_music"、"query_weather"）
    /// @param arguments 函数参数JSON对象
    /// @param toolCallId 工具调用ID，用于回传结果
    void handleCall(const QString &functionName, const QJsonObject &arguments,
                    const QString &toolCallId);

public slots:
    /// 接收音乐搜索结果（从MusicService::searchCompleted）
    void onMusicSearchCompleted(const QList<MusicTrack> &results);

    /// 接收当前天气数据
    void onCurrentWeatherReady(const Weather::CurrentWeather &data);

    /// 接收小时预报数据
    void onHourlyForecastReady(const QList<Weather::HourlyForecast> &data);

    /// 接收日预报数据
    void onDailyForecastReady(const QList<Weather::DailyForecast> &data);

    /// 接收空气质量数据
    void onAirQualityReady(const Weather::AirQuality &data);

signals:
    /// 需要触发音乐搜索（传递给MusicService）
    void musicSearchRequested(const QString &keyword);

    /// 需要触发天气查询（传递给WeatherService）
    void weatherRequested(const QString &city);

private:
    /// 尝试发送天气结果给LLM（数据收集完毕时调用）
    void trySendWeatherResult();

    AIClient *m_aiClient;                   ///< AI客户端（用于回传结果）
    MusicService *m_musicService;           ///< 音乐服务引用
    MusicPlayer *m_musicPlayer;             ///< 音乐播放器引用
    WeatherService *m_weatherService;       ///< 天气服务引用

    // Function Calling 状态
    QString m_pendingToolCallId;            ///< 当前等待的tool_call_id
    QString m_pendingFunctionName;          ///< 当前等待的函数名
    bool m_pendingAutoPlay;                 ///< 搜索完成后是否自动播放

    // 天气数据收集
    bool m_weatherDataSent;                 ///< 天气数据是否已发回LLM
    Weather::CurrentWeather m_collectedCurrentWeather;
    QList<Weather::HourlyForecast> m_collectedHourly;
    QList<Weather::DailyForecast> m_collectedDaily;
    Weather::AirQuality m_collectedAirQuality;
};

#endif // FUNCTIONCALLHANDLER_H
