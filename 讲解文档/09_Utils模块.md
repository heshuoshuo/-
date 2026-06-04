# Utils模块逐行讲解

Utils是工具模块，提供日志和网络辅助功能，被其他所有模块使用。

---

## 文件1：`src/utils/Logger.h` — 日志类头文件

```cpp
class Logger : public QObject {
    Q_OBJECT

public:
    // 4个日志级别
    enum Level {
        Debug,    // 调试信息
        Info,     // 普通信息
        Warning,  // 警告
    Error     // 错误
    };

    static Logger* instance();  // 单例访问点

    void init(const QString &logFilePath = QString());  // 初始化
    void setMinLevel(Level level);  // 设置最低级别

    // 5个日志方法
    void log(Level level, const QString &category, const QString &message);
    void debug(const QString &category, const QString &message);
    void info(const QString &category, const QString &message);
    void warning(const QString &category, const QString &message);
    void error(const QString &category, const QString &message);

private:
    explicit Logger(QObject *parent = nullptr);  // 私有构造
    ~Logger();

    static void messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    QString levelString(Level level) const;

    static Logger *s_instance;     // 静态实例指针
    QFile m_logFile;               // 日志文件
    QTextStream m_fileStream;      // 文件流
    QMutex m_mutex;                // 互斥锁（线程安全）
    Level m_minLevel = Debug;      // 最低日志级别
};
```

**单例模式**：和 AppConfig 一样，全局只有一个 Logger 实例。

**QMutex 互斥锁**：多线程环境下保证日志不会写乱。

---

## 文件2：`src/utils/Logger.cpp` — 日志类实现

### 单例实现

```cpp
Logger* Logger::s_instance = nullptr;

Logger* Logger::instance()
{
    if (!s_instance) {
        s_instance = new Logger();
    }
    return s_instance;
}
```

### init（初始化日志系统）

```cpp
void Logger::init(const QString &logFilePath)
{
    QMutexLocker locker(&m_mutex);  // 加锁（自动释放）

    QString path = logFilePath;
    if (path.isEmpty()) {
        // 默认路径：AppDataLocation/app.log
        QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(appDataDir);
        path = appDataDir + "/app.log";
    }

    m_logFile.setFileName(path);
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append)) {
        m_fileStream.setDevice(&m_logFile);
    }

    // 接管Qt的消息处理系统
    qInstallMessageHandler(messageHandler);
}
```

**`qInstallMessageHandler`**：接管 `qDebug()`、`qWarning()` 等Qt内置日志，统一输出到同一个日志文件。

**`QMutexLocker`**：RAII风格的锁管理，构造时加锁，析构时自动解锁。

### log（核心日志方法）

```cpp
void Logger::log(Level level, const QString &category, const QString &message)
{
    if (level < m_minLevel) return;  // 低于最低级别不输出

    QMutexLocker locker(&m_mutex);

    // 格式：[2026-06-04 14:30:00.123] [INFO ] DigitalHuman: 数字人核心初始化完成
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString formatted = QString("[%1] [%2] %3: %4")
                            .arg(timestamp, levelString(level), category, message);

    // 输出到控制台
    fprintf(stderr, "%s\n", formatted.toLocal8Bit().constData());

    // 输出到文件
    if (m_logFile.isOpen()) {
        m_fileStream << formatted << "\n";
        m_fileStream.flush();  // 立即写入磁盘
    }
}
```

**双输出**：同时输出到控制台（stderr）和文件。

### 便捷方法

```cpp
void Logger::debug(const QString &category, const QString &message) {
    log(Debug, category, message);
}
void Logger::info(const QString &category, const QString &message) {
    log(Info, category, message);
}
void Logger::warning(const QString &category, const QString &message) {
    log(Warning, category, message);
}
void Logger::error(const QString &category, const QString &message) {
    log(Error, category, message);
}
```

### messageHandler（接管Qt消息）

```cpp
void Logger::messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Level level;
    switch (type) {
    case QtDebugMsg:    level = Debug; break;
    case QtInfoMsg:     level = Info; break;
    case QtWarningMsg:  level = Warning; break;
    case QtCriticalMsg: level = Error; break;
    case QtFatalMsg:    level = Error; break;
    }

    QString category = context.category ? QString(context.category) : "General";
    instance()->log(level, category, msg);
}
```

**作用**：当代码中使用 `qDebug() << "xxx"` 时，也会被这个函数捕获，统一格式化输出。

---

## 文件3：`src/utils/NetworkHelper.h` — 网络辅助类头文件

```cpp
class NetworkHelper : public QObject {
    Q_OBJECT

public:
    explicit NetworkHelper(QObject *parent = nullptr);

    void setTimeout(int msec);           // 设置超时（默认30秒）
    void setMaxRetries(int retries);     // 设置最大重试次数（默认3次）

    void get(const QNetworkRequest &request);                           // GET请求
    void post(const QNetworkRequest &request, const QJsonDocument &json); // POST JSON
    void post(const QNetworkRequest &request, const QByteArray &data);   // POST原始数据

    QNetworkRequest createRequest(const QString &url,
                                  const QString &bearerToken = QString()); // 创建请求

signals:
    void requestCompleted(QNetworkReply *reply);           // 请求成功
    void requestFailed(const QString &errorMessage, int httpStatusCode);  // 请求失败

private slots:
    void onReplyFinished(QNetworkReply *reply);   // 响应完成
    void onTimeout(QNetworkReply *reply);          // 超时

private:
    void setupTimeout(QNetworkReply *reply);       // 设置超时定时器
    void retryOrFail(QNetworkReply *reply, const QString &error);  // 重试或失败

    QNetworkAccessManager *m_networkManager;
    int m_timeoutMsec = 30000;     // 超时30秒
    int m_maxRetries = 3;          // 最多重试3次

    // 请求信息（用于重试）
    struct RequestInfo {
        QNetworkRequest request;   // 原始请求
        QByteArray postData;       // POST数据
        int retryCount = 0;        // 已重试次数
    };

    QMap<QNetworkReply*, RequestInfo> m_pendingRequests;  // 进行中的请求
    QMap<QNetworkReply*, QTimer*> m_timers;               // 超时定时器
};
```

---

## 文件4：`src/utils/NetworkHelper.cpp` — 网络辅助类实现

### 构造函数

```cpp
NetworkHelper::NetworkHelper(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &NetworkHelper::onReplyFinished);
}
```

### get / post（发送请求）

```cpp
void NetworkHelper::get(const QNetworkRequest &request)
{
    QNetworkReply *reply = m_networkManager->get(request);

    // 记录请求信息（用于超时重试）
    RequestInfo info;
    info.request = request;
    info.retryCount = 0;
    m_pendingRequests[reply] = info;

    setupTimeout(reply);  // 设置超时定时器
}

void NetworkHelper::post(const QNetworkRequest &request, const QByteArray &data)
{
    QNetworkReply *reply = m_networkManager->post(request, data);

    RequestInfo info;
    info.request = request;
    info.postData = data;  // 保存POST数据（重试时需要）
    info.retryCount = 0;
    m_pendingRequests[reply] = info;

    setupTimeout(reply);
}
```

### createRequest（创建带通用头的请求）

```cpp
QNetworkRequest NetworkHelper::createRequest(const QString &url, const QString &bearerToken)
{
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    if (!bearerToken.isEmpty()) {
        request.setRawHeader("Authorization", ("Bearer " + bearerToken).toUtf8());
    }

    return request;
}
```

### setupTimeout（设置超时）

```cpp
void NetworkHelper::setupTimeout(QNetworkReply *reply)
{
    QTimer *timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, [this, reply]() { onTimeout(reply); });
    timer->start(m_timeoutMsec);  // 30秒后触发
    m_timers[reply] = timer;
}
```

### onReplyFinished（处理响应）

```cpp
void NetworkHelper::onReplyFinished(QNetworkReply *reply)
{
    // 清理超时定时器
    if (m_timers.contains(reply)) {
        m_timers[reply]->stop();
        m_timers[reply]->deleteLater();
        m_timers.remove(reply);
    }

    if (reply->error() == QNetworkReply::NoError) {
        // 成功
        m_pendingRequests.remove(reply);
        emit requestCompleted(reply);
        reply->deleteLater();
    } else {
        // 失败 → 重试或报错
        retryOrFail(reply, reply->errorString());
    }
}
```

### onTimeout（超时处理）

```cpp
void NetworkHelper::onTimeout(QNetworkReply *reply)
{
    if (m_pendingRequests.contains(reply)) {
        reply->abort();  // 中止请求
        retryOrFail(reply, "请求超时");
    }
}
```

### retryOrFail（重试或失败）

```cpp
void NetworkHelper::retryOrFail(QNetworkReply *reply, const QString &error)
{
    if (!m_pendingRequests.contains(reply)) return;

    RequestInfo &info = m_pendingRequests[reply];

    if (info.retryCount < m_maxRetries) {
        // 还能重试
        info.retryCount++;
        Logger::instance()->warning("Network",
            QString("请求失败，正在重试 (%1/%2): %3")
                .arg(info.retryCount).arg(m_maxRetries).arg(error));

        // 重新发送请求
        QNetworkReply *newReply;
        if (info.postData.isEmpty()) {
            newReply = m_networkManager->get(info.request);
        } else {
            newReply = m_networkManager->post(info.request, info.postData);
        }

        // 把请求信息转移到新reply
        m_pendingRequests[newReply] = info;
        m_pendingRequests.remove(reply);
        setupTimeout(newReply);
        reply->deleteLater();
    } else {
        // 重试次数用完 → 失败
        m_pendingRequests.remove(reply);
        emit requestFailed(error, reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
        reply->deleteLater();
    }
}
```

**重试机制**：
```
请求 → 失败 → 重试1 → 失败 → 重试2 → 失败 → 重试3 → 失败 → emit requestFailed
```

**自动重试的好处**：网络抖动时不需要用户手动重试。

---

## Utils模块总结

```
Logger        → 单例日志（4级别，双输出控制台+文件，线程安全，接管Qt消息）
NetworkHelper → 网络辅助（超时控制，自动重试，通用请求头）

使用方式：
  Logger::instance()->info("DigitalHuman", "初始化完成");
  // 输出: [2026-06-04 14:30:00.123] [INFO ] DigitalHuman: 初始化完成

  NetworkHelper *helper = new NetworkHelper(this);
  helper->setTimeout(10000);  // 10秒超时
  helper->setMaxRetries(5);   // 最多重试5次
  helper->get(helper->createRequest("https://api.example.com/data"));
```

**OOP知识点**：
- **单例模式**：Logger 全局唯一
- **RAII**：QMutexLocker 自动管理锁
- **回调机制**：通过信号 `requestCompleted` / `requestFailed` 通知结果
