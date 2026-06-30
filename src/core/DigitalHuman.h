#ifndef DIGITALHUMAN_H
#define DIGITALHUMAN_H

#include <QObject>
#include <QTimer>
#include <QList>
#include <QJsonObject>
#include "AnimationState.h"
#include "WeatherData.h"
#include "MusicTrack.h"
#include "MusicPlayer.h"

class AIClient;
class AnimationManager;
class ChatHistory;
class MessageParser;
class MusicPlayer;
class MusicService;
class FunctionCallHandler;
class TTSService;
class STTService;
class WeatherService;

/**
 * @brief 数字人核心协调器
 *
 * 作为系统的核心，整合AI对话、动画、音乐、天气、TTS、STT六大模块。
 * 通过信号槽实现模块间解耦通信。
 *
 * OOP知识点：
 * - 组合关系（has-a）：包含各模块实例
 * - 多态：通过基类指针调用各服务，运行时动态绑定
 * - 信号槽机制：模块间解耦通信
 * - 封装：对外提供简洁接口，隐藏内部实现
 */
class DigitalHuman : public QObject
{
    Q_OBJECT

public:
    explicit DigitalHuman(QObject *parent = nullptr);
    ~DigitalHuman();

    /// 获取动画管理器（用于UI连接）
    AnimationManager* animationManager() const;

    /// 重新加载配置（设置变更时调用）
    void reloadConfig();

    /// 清空对话历史
    void clearHistory();

    /// 设置语音播报开关
    void setSpeechEnabled(bool enabled);

signals:
    // === 对话相关 ===
    /// AI回复就绪，UI应显示此消息
    void replyReady(const QString &reply);
    /// 发生错误，UI应显示错误提示
    void errorOccurred(const QString &error);

    // === 动画相关 ===
    /// 动画状态切换，AvatarWidget据此切换GIF
    void animationStateChanged(Animation::State state);

    // === 音乐相关 ===
    /// 音乐搜索结果就绪，MusicPlayerWidget更新列表
    void musicSearchResultsReady(const QList<MusicTrack> &results);
    /// 音乐播放状态变化（播放/暂停）
    void musicPlaybackStateChanged(bool isPlaying);
    /// 当前播放曲目切换
    void currentTrackChanged(const MusicTrack &track);

    // === 天气相关 ===
    /// 当前天气数据就绪
    void currentWeatherReady(const Weather::CurrentWeather &data);
    /// 24小时逐时预报就绪
    void hourlyForecastReady(const QList<Weather::HourlyForecast> &data);
    /// 7天每日预报就绪
    void dailyForecastReady(const QList<Weather::DailyForecast> &data);
    /// 天气预警信息就绪
    void weatherAlertsReady(const QList<Weather::WeatherAlert> &data);
    /// 分钟降水预报就绪
    void minutelyPrecipReady(const QList<Weather::MinutelyPrecip> &data);
    /// 空气质量数据就绪
    void airQualityReady(const Weather::AirQuality &data);

    // === 语音识别相关 ===
    /// 语音识别结果就绪
    void speechRecognized(const QString &text);
    /// 语音识别状态变化
    void listeningStateChanged(bool listening);

public slots:
    // === 对话 ===
    void onUserMessage(const QString &message);

    // === 音乐控制 ===
    void onMusicSearchRequested(const QString &keyword);
    void onMusicPlayRequested(int trackIndex);
    void onMusicPause();
    void onMusicResume();
    void onMusicNext();
    void onMusicPrev();
    void onMusicVolumeChanged(int percent);

    // === 天气查询 ===
    void onWeatherRequested(const QString &city);
    void onWeatherRefresh();

    // === 语音识别 ===
    void onStartListening();
    void onStopListening();

private slots:
    void onAiReply(const QString &reply);
    void onAiError(const QString &error);
    void onAiRequestStarted();
    void onAiRequestFinished();

    void onMusicSearchCompleted(const QList<MusicTrack> &results);
    void onMusicStateChanged(MusicPlayer::PlaybackState state);
    void onMusicTrackChanged(const MusicTrack &track);

    void onCurrentWeatherReady(const Weather::CurrentWeather &data);
    void onHourlyForecastReady(const QList<Weather::HourlyForecast> &data);
    void onDailyForecastReady(const QList<Weather::DailyForecast> &data);
    void onWeatherAlertsReady(const QList<Weather::WeatherAlert> &data);
    void onMinutelyPrecipReady(const QList<Weather::MinutelyPrecip> &data);
    void onAirQualityReady(const Weather::AirQuality &data);

private:
    void initModules();
    void connectSignals();

    AIClient *m_aiClient;
    AnimationManager *m_animationManager;
    ChatHistory *m_chatHistory;
    MessageParser *m_messageParser;
    MusicPlayer *m_musicPlayer;
    MusicService *m_musicService;
    WeatherService *m_weatherService;
    TTSService *m_ttsProvider;                 ///< TTS语音合成服务（多态基类指针）
    STTService *m_sttService;                   ///< STT语音识别服务（多态基类指针）
    FunctionCallHandler *m_functionCallHandler;
    bool m_speechEnabled;

    QString m_lastWeatherCity;
};

#endif // DIGITALHUMAN_H
