#include "DigitalHuman.h"
#include "AIClient.h"
#include "OpenAICompatibleClient.h"
#include "AIClientFactory.h"
#include "AnimationManager.h"
#include "ChatHistory.h"
#include "MessageParser.h"
#include "MusicPlayer.h"
#include "MusicService.h"
#include "SuolMusicService.h"
#include "MusicServiceFactory.h"
#include "WeatherService.h"
#include "QWeatherService.h"
#include "WeatherServiceFactory.h"
#include "TTSService.h"
#include "TTSServiceFactory.h"
#include "STTService.h"
#include "STTServiceFactory.h"
#include "FunctionCallHandler.h"
#include "AppConfig.h"
#include "Logger.h"
#include "AnimationState.h"
#include "WeatherData.h"
#include "MusicTrack.h"
#include <QList>
#include <QJsonDocument>
#include <QJsonArray>

DigitalHuman::DigitalHuman(QObject *parent)
    : QObject(parent)
    , m_speechEnabled(true)
{
    initModules();
    connectSignals();

    Logger::instance()->info("DigitalHuman", "数字人核心初始化完成");
}

DigitalHuman::~DigitalHuman()
{
}

AnimationManager* DigitalHuman::animationManager() const
{
    return m_animationManager;
}

void DigitalHuman::reloadConfig()
{
    AppConfig *config = AppConfig::instance();

    // 重新配置AI客户端
    m_aiClient->setApiKey(config->aiApiKey());
    OpenAICompatibleClient *oaClient = qobject_cast<OpenAICompatibleClient*>(m_aiClient);
    if (oaClient) {
        oaClient->setBaseUrl(config->aiBaseUrl());
        oaClient->setModel(config->aiModelName());
    }

    // 重新配置天气服务
    QWeatherService *qwService = qobject_cast<QWeatherService*>(m_weatherService);
    if (qwService) {
        qwService->setApiKey(config->weatherApiKey());
    }

    // 重新配置TTS（通过多态基类指针调用）
    m_ttsProvider->setToken(config->ttsToken());

    // 重新配置STT（通过多态基类指针调用）
    m_sttService->setToken(config->sttToken());

    Logger::instance()->info("DigitalHuman", "配置已重新加载");
}

void DigitalHuman::clearHistory()
{
    m_chatHistory->clear();
    m_aiClient->clearHistory();
}

void DigitalHuman::setSpeechEnabled(bool enabled)
{
    m_speechEnabled = enabled;
    if (!enabled) {
        m_ttsProvider->stop();
    }
}

void DigitalHuman::onUserMessage(const QString &message)
{
    // 保存用户消息到历史
    m_chatHistory->addMessage("user", message);

    // 意图分流：本地控制命令（暂停/上下首）直接执行，其余交给LLM通过Function Calling处理
    MessageParser::Result result = m_messageParser->parse(message);

    switch (result.intent) {
    case MessageParser::Intent::StopMusic:
        onMusicPause();
        m_chatHistory->addMessage("assistant", "好的，已暂停播放。");
        emit replyReady("好的，已暂停播放。");
        break;

    case MessageParser::Intent::NextTrack:
        onMusicNext();
        m_chatHistory->addMessage("assistant", "好的，切换下一首。");
        emit replyReady("好的，切换下一首。");
        break;

    case MessageParser::Intent::PrevTrack:
        onMusicPrev();
        m_chatHistory->addMessage("assistant", "好的，切换上一首。");
        emit replyReady("好的，切换上一首。");
        break;

    default:
        // 其他所有意图（聊天、播放音乐、搜索音乐、查询天气）
        // 全部交给LLM处理，通过Function Calling自动决定是否调用音乐/天气功能
        Logger::instance()->info("DigitalHuman",
            QString("发送消息到AI，意图: %1").arg(MessageParser::intentName(result.intent)));
        m_animationManager->switchState(Animation::State::Thinking);
        m_aiClient->sendMessage(message);
        break;
    }
}

void DigitalHuman::onAiReply(const QString &reply)
{
    // 保存AI回复
    m_chatHistory->addMessage("assistant", reply);

    // 动画：思考 -> 思考到结果过渡（会自动转到输出答案）
    m_animationManager->switchState(Animation::State::ThinkingToResult);

    // 语音播报（通过多态基类指针调用，运行时绑定到具体TTS实现）
    if (m_speechEnabled) {
        m_ttsProvider->speak(reply);
    } else {
        // 没有TTS时，用定时器控制动画结束
        QTimer::singleShot(3000, this, [this]() {
            if (m_animationManager->currentState() == Animation::State::OutputAnswer) {
                if (m_musicPlayer->playbackState() == MusicPlayer::Playing) {
                    m_animationManager->switchState(Animation::State::MusicListening);
                } else {
                    m_animationManager->switchState(Animation::State::Idle);
                }
            }
        });
    }

    // 发送回复到UI
    emit replyReady(reply);
}

void DigitalHuman::onAiError(const QString &error)
{
    m_animationManager->switchState(Animation::State::Idle);
    emit errorOccurred(error);
}

void DigitalHuman::onAiRequestStarted()
{
    Logger::instance()->info("DigitalHuman", "AI请求开始");
}

void DigitalHuman::onAiRequestFinished()
{
    Logger::instance()->info("DigitalHuman", "AI请求结束");
}

void DigitalHuman::onMusicSearchRequested(const QString &keyword)
{
    Logger::instance()->info("DigitalHuman", "搜索音乐: " + keyword);
    m_musicService->search(keyword);
}

void DigitalHuman::onMusicPlayRequested(int trackIndex)
{
    m_musicPlayer->playAt(trackIndex);
}

void DigitalHuman::onMusicPause()
{
    m_musicPlayer->pause();
}

void DigitalHuman::onMusicResume()
{
    m_musicPlayer->resume();
}

void DigitalHuman::onMusicNext()
{
    m_musicPlayer->next();
}

void DigitalHuman::onMusicPrev()
{
    m_musicPlayer->previous();
}

void DigitalHuman::onMusicVolumeChanged(int percent)
{
    m_musicPlayer->setVolume(percent);
}

void DigitalHuman::onMusicSearchCompleted(const QList<MusicTrack> &results)
{
    // 更新播放列表并通知UI
    m_musicPlayer->setPlaylist(results);
    emit musicSearchResultsReady(results);
}

void DigitalHuman::onMusicStateChanged(MusicPlayer::PlaybackState state)
{
    bool isPlaying = (state == MusicPlayer::Playing);
    emit musicPlaybackStateChanged(isPlaying);

    // 联动动画状态
    if (isPlaying) {
        // 音乐播放时，优先显示MusicListening（思考状态除外）
        if (m_animationManager->currentState() != Animation::State::Thinking
            && m_animationManager->currentState() != Animation::State::ThinkingToResult) {
            m_animationManager->switchState(Animation::State::MusicListening);
        }
    } else {
        // 音乐停止时，仅在当前是MusicListening且没有TTS播报时回到待机
        if (m_animationManager->currentState() == Animation::State::MusicListening
            && !m_ttsProvider->isSpeaking()) {
            m_animationManager->switchState(Animation::State::Idle);
        }
    }
}

void DigitalHuman::onMusicTrackChanged(const MusicTrack &track)
{
    emit currentTrackChanged(track);
}

void DigitalHuman::onWeatherRequested(const QString &city)
{
    Logger::instance()->info("DigitalHuman", "查询天气: " + city);
    m_lastWeatherCity = city;

    // 切换到天气输出动画
    m_animationManager->switchState(Animation::State::WeatherOutput);

    m_weatherService->fetchCurrentWeather(city);
    m_weatherService->fetchHourlyForecast(city);
    m_weatherService->fetchDailyForecast(city);
    m_weatherService->fetchWeatherAlerts(city);
    m_weatherService->fetchMinutelyPrecip(city);
    m_weatherService->fetchAirQuality(city);
}

void DigitalHuman::onWeatherRefresh()
{
    if (!m_lastWeatherCity.isEmpty()) {
        onWeatherRequested(m_lastWeatherCity);
    }
}

void DigitalHuman::onStartListening()
{
    Logger::instance()->info("DigitalHuman", "开始语音识别");
    m_sttService->startListening();
}

void DigitalHuman::onStopListening()
{
    Logger::instance()->info("DigitalHuman", "停止语音识别");
    m_sttService->stopListening();
}

void DigitalHuman::onCurrentWeatherReady(const Weather::CurrentWeather &data)
{
    emit currentWeatherReady(data);
}

void DigitalHuman::onHourlyForecastReady(const QList<Weather::HourlyForecast> &data)
{
    emit hourlyForecastReady(data);
}

void DigitalHuman::onDailyForecastReady(const QList<Weather::DailyForecast> &data)
{
    emit dailyForecastReady(data);
}

void DigitalHuman::onWeatherAlertsReady(const QList<Weather::WeatherAlert> &data)
{
    emit weatherAlertsReady(data);
}

void DigitalHuman::onMinutelyPrecipReady(const QList<Weather::MinutelyPrecip> &data)
{
    emit minutelyPrecipReady(data);
}

void DigitalHuman::onAirQualityReady(const Weather::AirQuality &data)
{
    emit airQualityReady(data);
}

void DigitalHuman::initModules()
{
    AppConfig *config = AppConfig::instance();

    // 创建AI客户端（工厂模式 - 多态）
    m_aiClient = AIClientFactory::createClient(config->aiProvider(), this);

    // 创建动画管理器
    m_animationManager = new AnimationManager(this);

    // 创建聊天历史
    m_chatHistory = new ChatHistory(this);

    // 创建意图解析器
    m_messageParser = new MessageParser(this);

    // 创建音乐播放器
    m_musicPlayer = new MusicPlayer(this);

    // 创建音乐服务（工厂模式 - 多态）
    m_musicService = MusicServiceFactory::createService(
        "QQ", config->musicApiToken(), this);

    // 创建天气服务（工厂模式 - 多态）
    m_weatherService = WeatherServiceFactory::createService("QWeather", this);
    QWeatherService *qwService = qobject_cast<QWeatherService*>(m_weatherService);
    if (qwService) {
        qwService->setApiKey(config->weatherApiKey());
    }

    // 创建TTS语音合成服务（工厂模式 - 多态）
    m_ttsProvider = TTSServiceFactory::createProvider("Suol", this);
    m_ttsProvider->setToken(config->ttsToken());

    // TTS播放结束时控制动画状态
    connect(m_ttsProvider, &TTSService::speechFinished, this, [this]() {
        if (m_animationManager->currentState() == Animation::State::OutputAnswer) {
            if (m_musicPlayer->playbackState() == MusicPlayer::Playing) {
                m_animationManager->switchState(Animation::State::MusicListening);
            } else {
                m_animationManager->switchState(Animation::State::Idle);
            }
        }
    });

    // 创建STT语音识别服务（工厂模式 - 多态）
    m_sttService = STTServiceFactory::createService(config->sttProvider(), this);
    m_sttService->setToken(config->sttToken());

    // STT识别结果转发给用户消息处理
    connect(m_sttService, &STTService::speechRecognized, this, [this](const QString &text) {
        Logger::instance()->info("DigitalHuman", "语音识别完成");
        emit speechRecognized(text);
        onUserMessage(text);
    });

    // STT识别状态转发给UI
    connect(m_sttService, &STTService::listeningStateChanged,
            this, &DigitalHuman::listeningStateChanged);
    connect(m_sttService, &STTService::errorOccurred,
            this, &DigitalHuman::errorOccurred);

    // 创建Function Calling处理器
    m_functionCallHandler = new FunctionCallHandler(m_aiClient, this);
    m_functionCallHandler->setMusicService(m_musicService);
    m_functionCallHandler->setMusicPlayer(m_musicPlayer);
    m_functionCallHandler->setWeatherService(m_weatherService);

    // FunctionCallHandler触发的搜索/查询转发给对应服务
    connect(m_functionCallHandler, &FunctionCallHandler::musicSearchRequested,
            this, &DigitalHuman::onMusicSearchRequested);
    connect(m_functionCallHandler, &FunctionCallHandler::weatherRequested,
            this, &DigitalHuman::onWeatherRequested);
}

void DigitalHuman::connectSignals()
{
    // AI客户端信号
    connect(m_aiClient, &AIClient::replyReceived,
            this, &DigitalHuman::onAiReply);
    connect(m_aiClient, &AIClient::errorOccurred,
            this, &DigitalHuman::onAiError);
    connect(m_aiClient, &AIClient::requestStarted,
            this, &DigitalHuman::onAiRequestStarted);
    connect(m_aiClient, &AIClient::requestFinished,
            this, &DigitalHuman::onAiRequestFinished);
    // Function Calling路由到处理器
    connect(m_aiClient, &AIClient::functionCallRequested,
            m_functionCallHandler, &FunctionCallHandler::handleCall);

    // 音乐服务信号（UI更新 + Function Calling处理）
    connect(m_musicService, &MusicService::searchCompleted,
            this, &DigitalHuman::onMusicSearchCompleted);
    connect(m_musicService, &MusicService::searchCompleted,
            m_functionCallHandler, &FunctionCallHandler::onMusicSearchCompleted);
    connect(m_musicService, &MusicService::errorOccurred,
            this, &DigitalHuman::errorOccurred);

    // 音乐播放器信号
    connect(m_musicPlayer, &MusicPlayer::stateChanged,
            this, &DigitalHuman::onMusicStateChanged);
    connect(m_musicPlayer, &MusicPlayer::currentTrackChanged,
            this, &DigitalHuman::onMusicTrackChanged);
    connect(m_musicPlayer, &MusicPlayer::errorOccurred,
            this, &DigitalHuman::errorOccurred);

    // 天气服务信号（UI更新 + Function Calling处理）
    connect(m_weatherService, &WeatherService::currentWeatherReady,
            this, &DigitalHuman::onCurrentWeatherReady);
    connect(m_weatherService, &WeatherService::currentWeatherReady,
            m_functionCallHandler, &FunctionCallHandler::onCurrentWeatherReady);
    connect(m_weatherService, &WeatherService::hourlyForecastReady,
            this, &DigitalHuman::onHourlyForecastReady);
    connect(m_weatherService, &WeatherService::hourlyForecastReady,
            m_functionCallHandler, &FunctionCallHandler::onHourlyForecastReady);
    connect(m_weatherService, &WeatherService::dailyForecastReady,
            this, &DigitalHuman::onDailyForecastReady);
    connect(m_weatherService, &WeatherService::dailyForecastReady,
            m_functionCallHandler, &FunctionCallHandler::onDailyForecastReady);
    connect(m_weatherService, &WeatherService::weatherAlertsReady,
            this, &DigitalHuman::onWeatherAlertsReady);
    connect(m_weatherService, &WeatherService::minutelyPrecipReady,
            this, &DigitalHuman::onMinutelyPrecipReady);
    connect(m_weatherService, &WeatherService::airQualityReady,
            this, &DigitalHuman::onAirQualityReady);
    connect(m_weatherService, &WeatherService::airQualityReady,
            m_functionCallHandler, &FunctionCallHandler::onAirQualityReady);
    connect(m_weatherService, &WeatherService::errorOccurred,
            this, &DigitalHuman::errorOccurred);

    // 动画管理器信号
    connect(m_animationManager, &AnimationManager::stateChanged,
            this, &DigitalHuman::animationStateChanged);
}
