#include "MockSTTService.h"
#include "Logger.h"
#include <QTimer>

MockSTTService::MockSTTService(QObject *parent)
    : STTService(parent)
    , m_listening(false)
{
}

void MockSTTService::startListening()
{
    if (m_listening) {
        return;
    }

    Logger::instance()->info("MockSTTService", "开始模拟语音识别");
    m_listening = true;
    emit listeningStateChanged(true);

    // 模拟识别延迟后返回结果
    QTimer::singleShot(3000, this, [this]() {
        if (m_listening) {
            m_listening = false;
            emit listeningStateChanged(false);
            emit speechRecognized("这是模拟识别的语音内容");
        }
    });
}

void MockSTTService::stopListening()
{
    if (!m_listening) {
        return;
    }

    m_listening = false;
    emit listeningStateChanged(false);
    Logger::instance()->info("MockSTTService", "停止模拟语音识别");

    // 停止时立即返回一个模拟结果
    QTimer::singleShot(500, this, [this]() {
        emit speechRecognized("播放一首晴天");
    });
}

bool MockSTTService::isListening() const
{
    return m_listening;
}

QString MockSTTService::serviceName() const
{
    return "模拟语音识别";
}
