#include "HttpSTTService.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QAudioFormat>
#include <QMediaDevices>

HttpSTTService::HttpSTTService(QObject *parent)
    : STTService(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_audioSource(nullptr)
    , m_audioDevice(nullptr)
    , m_listening(false)
{
}

HttpSTTService::~HttpSTTService()
{
    if (m_listening) {
        stopListening();
    }
}

void HttpSTTService::startListening()
{
    if (m_listening) {
        Logger::instance()->warning("HttpSTTService", "已在录音中");
        return;
    }

    // 配置音频格式：16kHz 16bit 单声道（语音识别常用格式）
    QAudioFormat format;
    format.setSampleRate(16000);
    format.setChannelCount(1);
    format.setSampleFormat(QAudioFormat::Int16);

    // 检查默认输入设备
    QAudioDevice deviceInfo = QMediaDevices::defaultAudioInput();
    if (deviceInfo.isNull()) {
        emit errorOccurred("未找到麦克风设备");
        return;
    }

    m_audioSource = new QAudioSource(deviceInfo, format, this);
    m_audioBuffer.clear();
    m_audioDevice = m_audioSource->start();

    if (!m_audioDevice) {
        emit errorOccurred("无法启动麦克风录音");
        delete m_audioSource;
        m_audioSource = nullptr;
        return;
    }

    connect(m_audioDevice, &QIODevice::readyRead, this, [this]() {
        m_audioBuffer.append(m_audioDevice->readAll());
    });

    m_listening = true;
    emit listeningStateChanged(true);
    Logger::instance()->info("HttpSTTService", "开始录音");
}

void HttpSTTService::stopListening()
{
    if (!m_listening) {
        return;
    }

    m_listening = false;

    if (m_audioSource) {
        m_audioSource->stop();
        // 读取剩余的音频数据
        if (m_audioDevice) {
            m_audioBuffer.append(m_audioDevice->readAll());
        }
        delete m_audioSource;
        m_audioSource = nullptr;
        m_audioDevice = nullptr;
    }

    emit listeningStateChanged(false);
    Logger::instance()->info("HttpSTTService",
        QString("录音结束，音频大小: %1 字节").arg(m_audioBuffer.size()));

    // 发送音频数据到API进行识别
    if (!m_audioBuffer.isEmpty()) {
        sendAudioData(m_audioBuffer);
    } else {
        emit errorOccurred("未录制到音频数据");
    }

    m_audioBuffer.clear();
}

bool HttpSTTService::isListening() const
{
    return m_listening;
}

QList<QPair<QByteArray, QByteArray>> HttpSTTService::additionalHeaders() const
{
    return {};
}

QByteArray HttpSTTService::buildRequestBody(const QByteArray &audioData)
{
    // 默认直接发送原始音频数据
    return audioData;
}

void HttpSTTService::sendAudioData(const QByteArray &audioData)
{
    QUrl url = buildApiUrl();
    if (!url.isValid()) {
        emit errorOccurred("语音识别API地址无效");
        return;
    }

    QNetworkRequest request(url);
    request.setRawHeader("User-Agent", "DigitalHuman/1.0");

    // 子类构建请求体（如JSON+base64）
    QByteArray body = buildRequestBody(audioData);

    // 添加子类自定义的请求头（如Content-Type: application/json）
    for (const auto &header : additionalHeaders()) {
        request.setRawHeader(header.first, header.second);
    }

    // 如果子类没设置Content-Type，默认用application/octet-stream
    bool hasContentType = false;
    for (const auto &header : additionalHeaders()) {
        if (header.first.toLower() == "content-type") {
            hasContentType = true;
            break;
        }
    }
    if (!hasContentType) {
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/octet-stream");
    }

    QNetworkReply *reply = m_networkManager->post(request, body);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            Logger::instance()->error("HttpSTTService",
                "语音识别请求失败: " + reply->errorString());
            emit errorOccurred("语音识别失败: " + reply->errorString());
            return;
        }

        QString text = parseResponse(reply->readAll());
        if (!text.isEmpty()) {
            Logger::instance()->info("HttpSTTService", "语音识别完成");
            emit speechRecognized(text);
        } else {
            emit errorOccurred("语音识别结果为空");
        }
    });
}
