# Core模块逐行讲解

Core模块是整个系统的核心，包含6个文件：DigitalHuman（协调器）、AppConfig（配置）、ChatHistory（聊天记录）、MessageParser（意图解析）、TTSService（语音合成）、FunctionCallHandler（函数调用处理）。

---

## 文件1：`src/core/DigitalHuman.h` — 核心协调器

### 前向声明

```cpp
class AIClient;
class AnimationManager;
class ChatHistory;
class MessageParser;
class MusicPlayer;
class MusicService;
class FunctionCallHandler;
class TTSService;
class WeatherService;
```

9个前向声明！因为 DigitalHuman 持有所有模块的指针，但不需要 include 它们的头文件（只需要指针）。

---

### 类声明

```cpp
class DigitalHuman : public QObject {
    Q_OBJECT
```

继承 QObject，使用信号槽。

---

### 公共方法

```cpp
AnimationManager* animationManager() const;  // 获取动画管理器
void reloadConfig();                          // 重新加载配置
void clearHistory();                          // 清空对话历史
void setSpeechEnabled(bool enabled);          // 语音播报开关
```

---

### 信号（通知UI）

```cpp
signals:
    // 对话
    void replyReady(const QString &reply);           // AI回复就绪
    void errorOccurred(const QString &error);        // 错误

    // 动画
    void animationStateChanged(Animation::State state);  // 动画状态变化

    // 音乐
    void musicSearchResultsReady(const QList<MusicTrack> &results);
    void musicPlaybackStateChanged(bool isPlaying);
    void currentTrackChanged(const MusicTrack &track);

    // 天气（6种数据）
    void currentWeatherReady(const Weather::CurrentWeather &data);
    void hourlyForecastReady(const QList<Weather::HourlyForecast> &data);
    void dailyForecastReady(const QList<Weather::DailyForecast> &data);
    void weatherAlertsReady(const QList<Weather::WeatherAlert> &data);
    void minutelyPrecipReady(const QList<Weather::MinutelyPrecip> &data);
    void airQualityReady(const Weather::AirQuality &data);
```

**DigitalHuman 的信号 = 对外接口**。UI只需要连接这些信号，不需要知道内部有哪些模块。

---

### 公共槽（UI调用）

```cpp
public slots:
    void onUserMessage(const QString &message);      // 用户发消息
    void onMusicSearchRequested(const QString &keyword);
    void onMusicPlayRequested(int trackIndex);
    void onMusicPause();
    void onMusicResume();
    void onMusicNext();
    void onMusicPrev();
    void onMusicVolumeChanged(int percent);
    void onWeatherRequested(const QString &city);
    void onWeatherRefresh();
```

UI的按钮/输入框连接到这些槽。

---

### 私有槽（内部事件处理）

```cpp
private slots:
    void onAiReply(const QString &reply);       // AI回复
    void onAiError(const QString &error);       // AI错误
    void onMusicSearchCompleted(...);            // 音乐搜索完成
    void onMusicStateChanged(...);               // 播放状态变化
    void onCurrentWeatherReady(...);             // 天气数据就绪
    // ... 共12个槽
```

---

### 私有成员

```cpp
private:
    void initModules();      // 初始化所有模块
    void connectSignals();   // 连接所有信号槽

    AIClient *m_aiClient;
    AnimationManager *m_animationManager;
    ChatHistory *m_chatHistory;
    MessageParser *m_messageParser;
    MusicPlayer *m_musicPlayer;
    MusicService *m_musicService;
    WeatherService *m_weatherService;
    TTSService *m_ttsService;
    FunctionCallHandler *m_functionCallHandler;
    bool m_speechEnabled;
    QString m_lastWeatherCity;
```

**组合关系（has-a）**：DigitalHuman 拥有9个模块的指针。

---

## 文件2：`src/core/DigitalHuman.cpp` — 核心协调器实现

### 构造函数

```cpp
DigitalHuman::DigitalHuman(QObject *parent)
    : QObject(parent)
    , m_speechEnabled(true)
{
    initModules();     // 第1步：创建所有模块
    connectSignals();  // 第2步：连接所有信号槽
}
```

两步初始化：先创建模块，再连接信号。

---

### initModules（创建所有模块）

```cpp
void DigitalHuman::initModules()
{
    AppConfig *config = AppConfig::instance();

    // AI客户端（工厂模式 + 多态）
    m_aiClient = AIClientFactory::createClient(config->aiProvider(), this);

    // 动画管理器
    m_animationManager = new AnimationManager(this);

    // 聊天历史
    m_chatHistory = new ChatHistory(this);

    // 意图解析器
    m_messageParser = new MessageParser(this);

    // 音乐播放器
    m_musicPlayer = new MusicPlayer(this);

    // 音乐服务（工厂模式 + 多态）
    m_musicService = MusicServiceFactory::createService("QQ", config->musicApiToken(), this);

    // 天气服务（工厂模式 + 多态）
    m_weatherService = WeatherServiceFactory::createService("QWeather", this);
    QWeatherService *qwService = qobject_cast<QWeatherService*>(m_weatherService);
    if (qwService) {
        qwService->setApiKey(config->weatherApiKey());
    }

    // TTS语音合成
    m_ttsService = new TTSService(this);
    m_ttsService->setToken(config->ttsToken());

    // TTS播放结束 → 控制动画
    connect(m_ttsService, &TTSService::speechFinished, this, [this]() {
        if (m_animationManager->currentState() == Animation::State::OutputAnswer) {
            if (m_musicPlayer->playbackState() == MusicPlayer::Playing) {
                m_animationManager->switchState(Animation::State::MusicListening);
            } else {
                m_animationManager->switchState(Animation::State::Idle);
            }
        }
    });

    // Function Calling处理器
    m_functionCallHandler = new FunctionCallHandler(m_aiClient, this);
    m_functionCallHandler->setMusicService(m_musicService);
    m_functionCallHandler->setMusicPlayer(m_musicPlayer);
    m_functionCallHandler->setWeatherService(m_weatherService);

    // FunctionCallHandler → DigitalHuman（转发搜索/查询）
    connect(m_functionCallHandler, &FunctionCallHandler::musicSearchRequested,
            this, &DigitalHuman::onMusicSearchRequested);
    connect(m_functionCallHandler, &FunctionCallHandler::weatherRequested,
            this, &DigitalHuman::onWeatherRequested);
}
```

**9个模块全部在这里创建**。每个模块的创建方式：
- 工厂创建：AI、音乐服务、天气服务
- 直接new：动画、历史、解析器、播放器、TTS、FunctionCallHandler

---

### connectSignals（连接所有信号槽）

```cpp
void DigitalHuman::connectSignals()
{
    // AI → DigitalHuman
    connect(m_aiClient, &AIClient::replyReceived, this, &DigitalHuman::onAiReply);
    connect(m_aiClient, &AIClient::errorOccurred, this, &DigitalHuman::onAiError);
    connect(m_aiClient, &AIClient::requestStarted, this, &DigitalHuman::onAiRequestStarted);
    connect(m_aiClient, &AIClient::requestFinished, this, &DigitalHuman::onAiRequestFinished);
    // AI的functionCallRequested → FunctionCallHandler
    connect(m_aiClient, &AIClient::functionCallRequested,
            m_functionCallHandler, &FunctionCallHandler::handleCall);

    // 音乐服务 → DigitalHuman + FunctionCallHandler
    connect(m_musicService, &MusicService::searchCompleted,
            this, &DigitalHuman::onMusicSearchCompleted);
    connect(m_musicService, &MusicService::searchCompleted,
            m_functionCallHandler, &FunctionCallHandler::onMusicSearchCompleted);

    // 音乐播放器 → DigitalHuman
    connect(m_musicPlayer, &MusicPlayer::stateChanged, this, &DigitalHuman::onMusicStateChanged);
    connect(m_musicPlayer, &MusicPlayer::currentTrackChanged, this, &DigitalHuman::onMusicTrackChanged);

    // 天气服务 → DigitalHuman + FunctionCallHandler（6个信号）
    connect(m_weatherService, &WeatherService::currentWeatherReady,
            this, &DigitalHuman::onCurrentWeatherReady);
    connect(m_weatherService, &WeatherService::currentWeatherReady,
            m_functionCallHandler, &FunctionCallHandler::onCurrentWeatherReady);
    // ... 其他5个天气信号同理

    // 动画管理器 → DigitalHuman
    connect(m_animationManager, &AnimationManager::stateChanged,
            this, &DigitalHuman::animationStateChanged);
}
```

**关键设计**：天气和音乐的信号同时发给两个接收者：
1. DigitalHuman → 转发给UI显示
2. FunctionCallHandler → 收集数据发回给AI

---

### onUserMessage（核心分流方法）

```cpp
void DigitalHuman::onUserMessage(const QString &message)
{
    m_chatHistory->addMessage("user", message);  // 保存到历史

    // 意图解析
    MessageParser::Result result = m_messageParser->parse(message);

    switch (result.intent) {
    case MessageParser::Intent::StopMusic:
        onMusicPause();
        emit replyReady("好的，已暂停播放。");
        break;

    case MessageParser::Intent::NextTrack:
        onMusicNext();
        emit replyReady("好的，切换下一首。");
        break;

    case MessageParser::Intent::PrevTrack:
        onMusicPrev();
        emit replyReady("好的，切换上一首。");
        break;

    default:
        // 其他全部交给AI处理
        m_animationManager->switchState(Animation::State::Thinking);
        m_aiClient->sendMessage(message);
        break;
    }
}
```

**分流逻辑**：
- 暂停/上一首/下一首 → 本地直接执行，不经过AI
- 其他（聊天、播放音乐、查天气） → 发给AI，由AI通过Function Calling决定调用什么

---

### onAiReply（AI回复处理）

```cpp
void DigitalHuman::onAiReply(const QString &reply)
{
    m_chatHistory->addMessage("assistant", reply);  // 保存历史

    // 动画：思考 → 思考到结果（1.5秒后自动→输出答案）
    m_animationManager->switchState(Animation::State::ThinkingToResult);

    // 语音播报
    if (m_speechEnabled) {
        m_ttsService->speak(reply);
    } else {
        // 没有TTS时，3秒后回到待机
        QTimer::singleShot(3000, this, [this]() {
            if (m_animationManager->currentState() == Animation::State::OutputAnswer) {
                m_animationManager->switchState(Animation::State::Idle);
            }
        });
    }

    emit replyReady(reply);  // 通知UI显示
}
```

**动画联动**：AI回复 → ThinkingToResult（显示过渡图片1.5秒） → OutputAnswer（播放说话GIF） → TTS播完 → Idle/MusicListening

---

### onMusicStateChanged（音乐动画联动）

```cpp
void DigitalHuman::onMusicStateChanged(MusicPlayer::PlaybackState state)
{
    bool isPlaying = (state == MusicPlayer::Playing);
    emit musicPlaybackStateChanged(isPlaying);

    if (isPlaying) {
        // 音乐播放时，切换到MusicListening动画（思考状态除外）
        if (m_animationManager->currentState() != Animation::State::Thinking
            && m_animationManager->currentState() != Animation::State::ThinkingToResult) {
            m_animationManager->switchState(Animation::State::MusicListening);
        }
    } else {
        // 音乐停止时，回到待机（仅在当前是MusicListening且没有TTS时）
        if (m_animationManager->currentState() == Animation::State::MusicListening
            && !m_ttsService->isSpeaking()) {
            m_animationManager->switchState(Animation::State::Idle);
        }
    }
}
```

**状态优先级**：Thinking > MusicListening > Idle。AI思考时不切换到音乐动画。

---

### onWeatherRequested（天气查询）

```cpp
void DigitalHuman::onWeatherRequested(const QString &city)
{
    m_lastWeatherCity = city;
    m_animationManager->switchState(Animation::State::WeatherOutput);

    // 同时请求6种天气数据
    m_weatherService->fetchCurrentWeather(city);
    m_weatherService->fetchHourlyForecast(city);
    m_weatherService->fetchDailyForecast(city);
    m_weatherService->fetchWeatherAlerts(city);
    m_weatherService->fetchMinutelyPrecip(city);
    m_weatherService->fetchAirQuality(city);
}
```

一次发出6个异步请求，每个请求回来时通过信号通知。

---

### reloadConfig（重新加载配置）

```cpp
void DigitalHuman::reloadConfig()
{
    AppConfig *config = AppConfig::instance();

    // 重新配置AI
    m_aiClient->setApiKey(config->aiApiKey());
    OpenAICompatibleClient *oaClient = qobject_cast<OpenAICompatibleClient*>(m_aiClient);
    if (oaClient) {
        oaClient->setBaseUrl(config->aiBaseUrl());
        oaClient->setModel(config->aiModelName());
    }

    // 重新配置天气
    QWeatherService *qwService = qobject_cast<QWeatherService*>(m_weatherService);
    if (qwService) {
        qwService->setApiKey(config->weatherApiKey());
    }

    // 重新配置TTS
    m_ttsService->setToken(config->ttsToken());
}
```

**`qobject_cast`**：Qt的类型转换，类似 `dynamic_cast`。把基类指针转成子类指针，调用子类独有的方法。

---

## 文件3：`src/core/AppConfig.h/.cpp` — 配置管理（单例）

### 头文件

```cpp
class AppConfig : public QObject {
    Q_OBJECT

public:
    static AppConfig* instance();  // 单例访问点

    // AI配置
    void setAiProvider(const QString &provider);
    QString aiProvider() const;
    void setAiApiKey(const QString &apiKey);
    QString aiApiKey() const;
    void setAiBaseUrl(const QString &url);
    QString aiBaseUrl() const;
    void setAiModelName(const QString &model);
    QString aiModelName() const;

    // 音乐配置
    void setMusicApiToken(const QString &token);
    QString musicApiToken() const;

    // 天气配置
    void setWeatherApiKey(const QString &apiKey);
    QString weatherApiKey() const;

    // TTS配置
    void setTtsToken(const QString &token);
    QString ttsToken() const;

    // UI配置
    void setWindowSize(int width, int height);
    int windowWidth() const;
    int windowHeight() const;

signals:
    void configChanged(const QString &key);

private:
    explicit AppConfig(QObject *parent = nullptr);  // 私有构造
    static AppConfig *s_instance;                    // 静态实例指针
    QSettings *m_settings;                           // Qt配置管理器
};
```

**单例模式**：
- `static AppConfig *s_instance` — 全局唯一实例
- `static AppConfig* instance()` — 获取实例的唯一入口
- 私有构造函数 — 外部不能 `new AppConfig()`

### 实现

```cpp
AppConfig* AppConfig::s_instance = nullptr;  // 静态变量初始化

AppConfig::AppConfig(QObject *parent)
    : QObject(parent)
{
    // 配置文件路径：C:/Users/用户名/AppData/Local/classunited/config.ini
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(configPath);
    m_settings = new QSettings(configPath + "/config.ini", QSettings::IniFormat, this);

    // 首次运行时设置默认值
    if (!m_settings->contains("ai/provider")) {
        m_settings->setValue("ai/provider", "DeepSeek");
        m_settings->setValue("ai/apiKey", "");
        m_settings->setValue("ai/baseUrl", "https://api.deepseek.com/v1");
        m_settings->setValue("ai/modelName", "deepseek-chat");
        m_settings->setValue("music/apiToken", "306B1389EA75D573C5CC9E5721E26677");
        m_settings->setValue("weather/apiKey", "");
        m_settings->setValue("tts/token", "306B1389EA75D573C5CC9E5721E26677");
        m_settings->sync();  // 立即写入磁盘
    }
}

AppConfig* AppConfig::instance()
{
    if (!s_instance) {
        s_instance = new AppConfig();  // 第一次调用时创建
    }
    return s_instance;
}
```

**QSettings**：Qt的配置管理类，自动读写INI文件。`setValue` 写入，`value` 读取。

**每个getter/setter都是同样的模式**：
```cpp
void AppConfig::setAiApiKey(const QString &apiKey) {
    m_settings->setValue("ai/apiKey", apiKey);  // 写入INI
    emit configChanged("ai/apiKey");             // 通知配置变化
}
QString AppConfig::aiApiKey() const {
    return m_settings->value("ai/apiKey").toString();  // 从INI读取
}
```

---

## 文件4：`src/core/ChatHistory.h/.cpp` — 聊天记录

### 头文件

```cpp
class ChatHistory : public QObject {
    Q_OBJECT

public:
    // 内部结构体
    struct Message {
        QString role;       // "user", "assistant", "system"
        QString content;    // 消息内容
        QString timestamp;  // 时间戳

        QJsonObject toJson() const;
        static Message fromJson(const QJsonObject &obj);
    };

    explicit ChatHistory(QObject *parent = nullptr);

    void addMessage(const QString &role, const QString &content);
    QList<Message> messages() const;
    int count() const;
    void clear();
    void save();   // 保存到文件
    void load();   // 从文件加载
    void setMaxHistory(int maxCount);
    QJsonArray buildApiMessages(const QString &systemPrompt) const;

private:
    QString filePath() const;  // 聊天记录文件路径
    QList<Message> m_messages;
    int m_maxHistory = 100;
};
```

**Message 是嵌套结构体**：定义在 ChatHistory 内部，用 `ChatHistory::Message` 访问。

### 实现

```cpp
ChatHistory::ChatHistory(QObject *parent) : QObject(parent) {
    load();  // 构造时自动加载历史记录
}

void ChatHistory::addMessage(const QString &role, const QString &content)
{
    Message msg;
    msg.role = role;
    msg.content = content;
    msg.timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    m_messages.append(msg);

    // 超过100条时删除最早的
    while (m_messages.size() > m_maxHistory) {
        m_messages.removeFirst();
    }

    save();  // 每次添加都保存
}
```

**持久化**：聊天记录保存为JSON文件，应用重启后自动恢复。

```cpp
void ChatHistory::save()
{
    QJsonArray arr;
    for (const auto &msg : m_messages) {
        arr.append(msg.toJson());  // Message → JSON
    }

    QJsonDocument doc(arr);
    QString path = filePath();  // AppDataLocation/chat_history.json

    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}

void ChatHistory::load()
{
    QFile file(filePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) return;

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isArray()) return;

    m_messages.clear();
    for (const auto &val : doc.array()) {
        m_messages.append(Message::fromJson(val.toObject()));
    }
}
```

**buildApiMessages**：构建发给AI的消息数组
```cpp
QJsonArray ChatHistory::buildApiMessages(const QString &systemPrompt) const
{
    QJsonArray arr;
    // 第1条：系统提示词
    if (!systemPrompt.isEmpty()) {
        QJsonObject sysMsg;
        sysMsg["role"] = "system";
        sysMsg["content"] = systemPrompt;
        arr.append(sysMsg);
    }
    // 后续：历史消息
    for (const auto &msg : m_messages) {
        QJsonObject obj;
        obj["role"] = msg.role;
        obj["content"] = msg.content;
        arr.append(obj);
    }
    return arr;
}
```

---

## 文件5：`src/core/MessageParser.h/.cpp` — 意图解析器

### 头文件

```cpp
class MessageParser : public QObject {
    Q_OBJECT

public:
    // 7种意图
    enum class Intent {
        Chat,           // 普通聊天
        PlayMusic,      // 播放音乐
        SearchMusic,    // 搜索音乐
        StopMusic,      // 停止音乐
        NextTrack,      // 下一曲
        PrevTrack,      // 上一曲
        QueryWeather    // 查询天气
    };
    Q_ENUM(Intent)  // 注册到元对象系统

    // 解析结果
    struct Result {
        Intent intent = Intent::Chat;
        QString parameter;  // 提取的参数
    };

    Result parse(const QString &message) const;
    static QString intentName(Intent intent);

private:
    bool containsAny(const QString &message, const QStringList &keywords) const;
    QString extractParameter(const QString &message, const QStringList &keywords) const;
};
```

### 实现（关键词匹配）

```cpp
MessageParser::Result MessageParser::parse(const QString &message) const
{
    Result result;
    QString msg = message.trimmed().toLower();  // 转小写

    // 按优先级匹配（天气 > 停止 > 下一曲 > 上一曲 > 搜索 > 播放 > 聊天）

    QStringList weatherKeywords = {"天气", "气温", "温度", "下雨", "下雪"};
    if (containsAny(msg, weatherKeywords)) {
        result.intent = Intent::QueryWeather;
        result.parameter = extractParameter(message, {"天气", "气温"});
        return result;
    }

    QStringList stopKeywords = {"停止播放", "暂停播放", "不要放了", "别放了"};
    if (containsAny(msg, stopKeywords)) {
        result.intent = Intent::StopMusic;
        return result;
    }

    // ... 其他意图同理

    // 默认：普通聊天
    result.intent = Intent::Chat;
    return result;
}
```

**extractParameter**：提取关键词后面的内容
```cpp
QString MessageParser::extractParameter(const QString &message, const QStringList &keywords) const
{
    for (const QString &keyword : keywords) {
        int idx = message.indexOf(keyword);
        if (idx >= 0) {
            // "播放周杰伦的歌" → keyword="播放" → param="周杰伦的歌"
            QString param = message.mid(idx + keyword.length()).trimmed();
            // 去掉连接词："周杰伦的歌" → "周杰伦"
            static QRegularExpression regEx("^(的|了|吧|吗|呢|啊)\\s*");
            param.remove(regEx);
            return param.trimmed();
        }
    }
    return QString();
}
```

**注意**：MessageParser 只处理本地控制命令（暂停/上下首），其他意图全部交给AI处理。

---

## 文件6：`src/core/TTSService.h/.cpp` — 语音合成

### 头文件

```cpp
class TTSService : public QObject {
    Q_OBJECT

public:
    explicit TTSService(QObject *parent = nullptr);
    void setToken(const QString &token);
    void speak(const QString &text);   // 合成并播放
    void stop();                        // 停止播放
    bool isSpeaking() const;

signals:
    void speechStarted();               // 播放开始
    void speechFinished();              // 播放结束
    void errorOccurred(const QString &error);

private:
    QNetworkAccessManager *m_networkManager;
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    QString m_token;
    bool m_speaking;
};
```

### 实现

```cpp
TTSService::TTSService(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_speaking(false)
{
    // 初始化音频播放设备
    m_audioOutput = new QAudioOutput(this);
    m_audioOutput->setVolume(1.0);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audioOutput);

    // TTS API响应回来时
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, [this](QNetworkReply *reply) {
        reply->deleteLater();
        // 解析JSON，获取MP3 URL
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        QJsonObject root = doc.object();
        QString mp3Url = root["tts"].toString();
        if (!mp3Url.isEmpty()) {
            m_player->setSource(QUrl(mp3Url));  // 设置音频URL
            m_player->play();                    // 开始播放
            emit speechStarted();
        }
    });

    // 播放状态变化：自然播放完毕时通知
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, [this](QMediaPlayer::PlaybackState state) {
        if (state == QMediaPlayer::StoppedState && m_speaking) {
            m_speaking = false;
            emit speechFinished();
        }
    });
}

void TTSService::speak(const QString &text)
{
    if (m_token.isEmpty()) return;

    QString msg = text.left(500);  // 截取前500字
    msg.replace("\n", "。");       // 换行转句号

    // 百度度雨萌邻家女孩(id=6543)
    QString url = QString("https://api.suol.cc/v1/zs_tts.php?m_token=%1&type=baidu&msg=%2&id=6543")
                      .arg(m_token, QUrl::toPercentEncoding(msg));

    m_speaking = true;
    m_networkManager->get(QNetworkRequest(QUrl(url)));  // GET请求
}
```

**TTS流程**：
```
speak("你好呀") → HTTP GET → API返回MP3 URL → QMediaPlayer播放 → speechFinished
```

---

## 文件7：`src/core/FunctionCallHandler.h/.cpp` — 函数调用处理器

### 头文件

```cpp
class FunctionCallHandler : public QObject {
    Q_OBJECT

public:
    explicit FunctionCallHandler(AIClient *aiClient, QObject *parent = nullptr);

    void setMusicService(MusicService *service);
    void setMusicPlayer(MusicPlayer *player);
    void setWeatherService(WeatherService *service);

    void handleCall(const QString &functionName, const QJsonObject &arguments,
                    const QString &toolCallId);

public slots:
    void onMusicSearchCompleted(const QList<MusicTrack> &results);
    void onCurrentWeatherReady(const Weather::CurrentWeather &data);
    void onHourlyForecastReady(const QList<Weather::HourlyForecast> &data);
    void onDailyForecastReady(const QList<Weather::DailyForecast> &data);
    void onAirQualityReady(const Weather::AirQuality &data);

signals:
    void musicSearchRequested(const QString &keyword);
    void weatherRequested(const QString &city);

private:
    void trySendWeatherResult();  // 尝试发送天气数据给AI

    AIClient *m_aiClient;
    MusicService *m_musicService;
    MusicPlayer *m_musicPlayer;
    WeatherService *m_weatherService;

    // Function Calling状态
    QString m_pendingToolCallId;
    QString m_pendingFunctionName;
    bool m_pendingAutoPlay;

    // 天气数据收集
    bool m_weatherDataSent;
    Weather::CurrentWeather m_collectedCurrentWeather;
    QList<Weather::HourlyForecast> m_collectedHourly;
    QList<Weather::DailyForecast> m_collectedDaily;
    Weather::AirQuality m_collectedAirQuality;
};
```

### handleCall（处理函数调用）

```cpp
void FunctionCallHandler::handleCall(const QString &functionName,
                                     const QJsonObject &arguments,
                                     const QString &toolCallId)
{
    m_pendingToolCallId = toolCallId;
    m_pendingFunctionName = functionName;

    if (functionName == "search_music") {
        QString keyword = arguments["keyword"].toString();
        m_pendingAutoPlay = arguments["auto_play"].toBool(false);
        if (!keyword.isEmpty()) {
            emit musicSearchRequested(keyword);  // 触发搜索
        } else {
            m_aiClient->sendToolResult(toolCallId, "{\"error\": \"缺少搜索关键词\"}");
        }
    } else if (functionName == "query_weather") {
        QString city = arguments["city"].toString();
        if (city.isEmpty()) {
            m_aiClient->sendToolResult(toolCallId, "{\"error\": \"请提供城市名称\"}");
            return;
        }
        // 初始化数据收集
        m_weatherDataSent = false;
        m_collectedCurrentWeather = Weather::CurrentWeather();
        m_collectedHourly.clear();
        m_collectedDaily.clear();
        m_collectedAirQuality = Weather::AirQuality();
        emit weatherRequested(city);  // 触发天气查询
    }
}
```

**两种函数调用**：
- `search_music` → 触发搜索 → 等待 `onMusicSearchCompleted`
- `query_weather` → 触发查询 → 等待多个天气数据回来

### onMusicSearchCompleted（音乐结果回传）

```cpp
void FunctionCallHandler::onMusicSearchCompleted(const QList<MusicTrack> &results)
{
    // 只在Function Calling触发时处理
    if (m_pendingToolCallId.isEmpty() || m_pendingFunctionName != "search_music") return;

    // 构建结果JSON
    QJsonArray tracks;
    for (int i = 0; i < results.size(); ++i) {
        QJsonObject track;
        track["index"] = i;
        track["title"] = results[i].title();
        track["artist"] = results[i].artist();
        tracks.append(track);
    }
    QJsonObject resultObj;
    resultObj["tracks"] = tracks;
    resultObj["count"] = results.size();

    // 回传给AI
    m_aiClient->sendToolResult(m_pendingToolCallId,
        QString::fromUtf8(QJsonDocument(resultObj).toJson(QJsonDocument::Compact)));

    // 自动播放第一首
    if (m_pendingAutoPlay && !results.isEmpty() && m_musicPlayer) {
        m_musicPlayer->playAt(0);
    }
}
```

### trySendWeatherResult（天气数据收集）

```cpp
void FunctionCallHandler::trySendWeatherResult()
{
    // 条件检查：必须是天气调用，且未发送过，且有当前天气数据
    if (m_pendingToolCallId.isEmpty() || m_pendingFunctionName != "query_weather" || m_weatherDataSent)
        return;
    if (m_collectedCurrentWeather.cityName().isEmpty())
        return;  // 没有当前天气数据就不发

    m_weatherDataSent = true;

    // 构建完整天气JSON
    QJsonObject resultObj;
    resultObj["city"] = m_collectedCurrentWeather.cityName();
    resultObj["condition"] = m_collectedCurrentWeather.description();
    resultObj["temperature"] = m_collectedCurrentWeather.temperature();
    // ... 更多字段

    // 空气质量
    if (m_collectedAirQuality.aqi() > 0) {
        QJsonObject air;
        air["aqi"] = m_collectedAirQuality.aqi();
        air["category"] = m_collectedAirQuality.category();
        resultObj["airQuality"] = air;
    }

    // 24小时预报摘要（取前8个小时）
    if (!m_collectedHourly.isEmpty()) {
        QJsonArray hourly;
        for (int i = 0; i < qMin(8, m_collectedHourly.size()); ++i) {
            QJsonObject h;
            h["time"] = m_collectedHourly[i].time().toString("hh:mm");
            h["temp"] = m_collectedHourly[i].temperature();
            hourly.append(h);
        }
        resultObj["hourlyForecast"] = hourly;
    }

    // 7天预报摘要
    if (!m_collectedDaily.isEmpty()) { /* 同理 */ }

    // 回传给AI
    m_aiClient->sendToolResult(m_pendingToolCallId,
        QString::fromUtf8(QJsonDocument(resultObj).toJson(QJsonDocument::Compact)));
}
```

**数据收集策略**：天气有6种数据，但不等全部回来。只要"当前天气"数据到了就立即发送（因为当前天气最重要），其他数据到了就补充。

---

## Core模块总结

```
DigitalHuman       → 协调器（组合9个模块，信号路由，状态联动）
AppConfig          → 单例配置（QSettings读写INI文件）
ChatHistory        → 聊天记录（JSON持久化，最多100条）
MessageParser      → 意图解析（关键词匹配7种意图）
TTSService         → 语音合成（HTTP GET获取MP3 URL → QMediaPlayer播放）
FunctionCallHandler → 函数调用（处理search_music/query_weather，收集数据回传AI）

数据流（完整链路）：
  用户输入"播放周杰伦的歌"
    → DigitalHuman::onUserMessage()
    → MessageParser::parse() → Intent::PlayMusic（默认走AI）
    → m_aiClient->sendMessage("播放周杰伦的歌")
    → AI返回 tool_calls: search_music("周杰伦")
    → FunctionCallHandler::handleCall()
    → emit musicSearchRequested("周杰伦")
    → DigitalHuman::onMusicSearchRequested()
    → m_musicService->search("周杰伦")
    → 5个并发HTTP请求 → 收集结果
    → FunctionCallHandler::onMusicSearchCompleted()
    → sendToolResult给AI
    → AI回复"好的，找到5首周杰伦的歌~"
    → DigitalHuman::onAiReply()
    → 动画切换 + TTS播报 + emit replyReady
    → UI显示回复
```

**设计模式**：
- **单例**：AppConfig（全局配置）
- **工厂**：AIClientFactory、MusicServiceFactory、WeatherServiceFactory
- **中介者**：DigitalHuman 协调所有模块
- **状态机**：AnimationManager 管理动画状态转换
